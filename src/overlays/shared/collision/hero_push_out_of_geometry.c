/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct CollisionMoby CollisionMoby;

typedef struct {
    u8 pad0[0x10];
    CollisionMoby *collision;
} MobyClass;

struct CollisionMoby {
    u8 pad0[0x24];
    MobyClass *moby_class;
    u8 pad28[0x98 - 0x28];
    CollisionMoby *collision;
};

typedef struct {
    u8 pad0[0xAC];
    CollisionMoby **vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[4];
} Moby;

typedef struct {
    u8 pad0[0x20];
    vu0_q basis[4];
    u8 pad60[0xA0 - 0x60];
    vu0_q position;
    u8 padB0[0x1D0 - 0xB0];
    vu0_q f1D0;
    vu0_q hit_position;
    f32 f1F0;
    f32 f1F4;
    u8 pad1F8[0x204 - 0x1F8];
    f32 radius;
    u8 pad208[0x20C - 0x208];
    s32 hit_moby;
    u8 pad210[0x226 - 0x210];
    u8 hit_wall;
    u8 pad227[0x270 - 0x227];
    vu0_q down;
    u8 pad280[0x39E - 0x280];
    s16 piece_collision_skip_timer;
    s16 no_collision_timer;
    u8 pad3A2[0x3D6 - 0x3A2];
    s16 f3D6;
    u8 pad3D8[0x22F0 - 0x3D8];
    Moby *weapon_moby;
    u8 pad22F4[0x2314 - 0x22F4];
    s32 weapon_equip_state;
    u8 pad2318[0x25C4 - 0x2318];
    f32 time_step;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    s32 previous_state;
    u8 pad25DC[0x2659 - 0x25DC];
    u8 gravity_mode;
    u8 pad265A[0x266D - 0x265A];
    u8 is_local;
    u8 pad266E[0x2E18 - 0x266E];
    s16 f2E18;
    u8 pad2E1A[0x2EF0 - 0x2E1A];
    Moby *moby;
} Hero;

typedef struct {
    u8 pad0[0x18];
    s32 moby;
    s32 f1C;
    vu0_q point;
    vu0_q standing_position;
    vu0_q normal;
} CollisionHit;

extern s32 game_state;
extern f32 frame_time_scale;
extern s32 current_level[1];
extern s32 D_0021E708;
extern s32 current_challenge_id[1];
extern CollisionHit collision_hit;
extern s32 coll_sphere_push(vu0_q *, f32, s32, void *);
extern s32 coll_sphere_collision_pieces(vu0_q *, s32, f32);
extern void hero_offset_up(Hero *, vu0_q *, vu0_q *, f32);
extern s32 hero_probe_capsule(vu0_q *, f32, f32, s32, void *);
extern void hero_push_out_of_path_walls(Hero *);

/* Two pairs as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v, vu0_q *saved) {
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Is a length above a limit? */
static __inline__ s32 longer(f32 length, f32 limit) {
    return limit < length;
}

/* What the hero holds in its hand, or 0. */
static __inline__ Moby *held(Hero *hero) {
    if (hero->weapon_equip_state == 2) return hero->weapon_moby;
    return 0;
}

/* Where the last hit was, where the body can stand, and the way the surface faces. */
static __inline__ vu0_q *hit_point(void) {
    return &collision_hit.point;
}
static __inline__ vu0_q *hit_place(void) {
    return &collision_hit.standing_position;
}
static __inline__ vu0_q *hit_normal(void) {
    return &collision_hit.normal;
}

/* A radius for a scale. */
static __inline__ f32 step(f32 x) { return x * 0.45f; }

/* How far a vector goes up in a matrix. */
static __inline__ vu0_q along(const vu0_q *m, vu0_q v) {
    s32 acc;

    return vu0_sum_acc(vu0_mul(m[2], v), vu0_ones(), acc);
}

/* Pushes the hero out of what it touches, up to eight times, around the middle of its body in the current state. Returns
   1 when that is done, -1 when it was moved too far; at the 15th attempt it then goes only its own radius that way. */
s32 hero_push_out_of_geometry(Hero *hero, s32 attempt) {
    vu0_q saved[3];
    vu0_q offset;
    vu0_q start;
    vu0_q moved;
    s32 tilted;
    s32 kind;
    s32 flags;
    s32 tries;
    s32 i;
    s32 hit;
    s32 acc;

    if (current_level[0] == 31 && current_challenge_id[0] == 0 && game_state == 2) {
        return 1;
    }
    if (hero->no_collision_timer != 0) {
        return 1;
    }
    start = hero->position;
    qzero_r(&offset);
    if (hero->f2E18 != 0) {
        hero_push_out_of_path_walls(hero);
        hero->f2E18 = 0;
    }
    tilted = 0;
    saved[0] = along(hero->basis, hero->down);
    if (-0.92f < vu0_read_x(saved[0])) {
        tilted = 1;
    }
    switch (hero->state_type) {
    case 0x11:
        break;
    case 0xF:
        offset = vu0_zero();
        offset = vu0_set_z(offset, vu0_const_x(0x3F4CCCCD));
        offset = vu0_turn(offset, hero->moby->basis);
        break;
    default:
        if (hero->gravity_mode != 0 || hero->f3D6 != 0 || tilted) {
            if (hero->gravity_mode == 1 || hero->f3D6 != 0) {
                offset = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F19999A, 0));
                offset = saved[0] = vu0_turn4(offset, hero->basis);
            } else if (D_0021E708 != 0) {
                hero_offset_up(hero, &offset, &offset, 0.77f);
            } else {
                offset = join(vu0_pair_const_q(0, 0), vu0_load_pair(hero->f1F4, 0));
                offset = saved[0] = vu0_turn4(offset, hero->basis);
            }
        } else {
            offset = vu0_set_z(offset, vu0_load_x(hero->f1F4));
        }
        break;
    }
    kind = 0;
    hero->position = vu0_add_xyz(hero->position, offset);
    if (hero->state == 0x7E || (hero->state == 0x99 && hero->previous_state == 0x7E)) {
        kind = 13;
    }
    if (hero->state == 0x68 || hero->state == 0x7A) {
        kind = 3;
    }
    flags = (kind << 8) | 0x24;
    tries = hero->is_local != 0 ? 8 : 1;
    for (i = 0; i < tries; i++) {
        if (hero->state_type == 0x11) {
            if (coll_sphere_push(&hero->position, 0.6f, flags, hero->moby) == 0) {
                break;
            }
        } else if (hero->state_type == 0xF) {
            if (coll_sphere_push(&hero->position, step(frame_time_scale) * hero->time_step, flags, hero->moby) == 0) {
                break;
            }
        } else {
            if (hero->gravity_mode != 0 || tilted) {
                vu0_q *position = &hero->position;

                hit = coll_sphere_push(position, hero->radius, flags, hero->moby);
                if (hero->piece_collision_skip_timer == 0) {
                    hit |= coll_sphere_collision_pieces(position, 0, hero->radius);
                }
            } else {
                f32 height = hero->f1F0 - hero->f1F4;
                CollisionMoby *other = 0;
                Moby *moby;
                s32 linked;
                vu0_q *position;

                height = height > 0.05f ? height : 0.05f;
                moby = held(hero);
                if (moby != 0 && moby->class_id == 0x2094) {
                    other = *moby->vars;
                }
                linked = 0;
                if (other != 0) {
                    linked = other->collision != 0;
                    other->collision = 0;
                }
                position = &hero->position;
                hit = hero_probe_capsule(position, hero->radius, height, flags, hero->moby);
                if (hero->piece_collision_skip_timer == 0) {
                    hit |= coll_sphere_collision_pieces(position, 0, hero->radius);
                }
                if (other != 0 && linked) {
                    other->collision = other->moby_class->collision;
                }
            }
            if (hit == 0) {
                break;
            }
        }
        hero->position = *hit_place();
        hero->f1D0 = *hit_normal();
        hero->hit_position = *hit_point();
        hero->hit_wall = 1;
        hero->hit_moby = collision_hit.moby;
    }
    hero->position = vu0_sub_xyz(hero->position, offset);
    moved = vu0_sub_xyz(hero->position, start);
    if ((u8)longer(length(moved, &saved[1]), hero->radius * 2.0f)) {
        if (attempt == 15) {
            moved = vu0_max_x(moved, vu0_const_x(0xC4000000));
            moved = vu0_min_x(moved, vu0_const_x(0x44000000));
            moved = vu0_max_y(moved, vu0_const_x(0xC4000000));
            moved = vu0_min_y(moved, vu0_const_x(0x44000000));
            moved = vu0_max_z(moved, vu0_const_x(0xC4000000));
            moved = vu0_min_z(moved, vu0_const_x(0x44000000));
            hero->position = vu0_to_quad(vu0_add_xyz(start, vu0_resize_in(moved, hero->radius, saved)));
        }
        return -1;
    }
    return 1;
}
