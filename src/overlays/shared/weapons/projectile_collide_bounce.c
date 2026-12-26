/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-regmove */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *info;
    u8 pad28[0x94];
    s16 classId;
    u8 padBE[2];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0x2F14];
    s32 id;
} Player;

typedef struct {
    vu0_q normal;
    vu0_q position;
    vu0_q velocity;
    Moby *ignore;
    s32 *passes;
    s32 passCount;
    f32 radius;
    f32 bounce;
    f32 limit;
    u8 pad48[4];
    s32 flags;
    s32 sticks;
    s32 material;
    s32 hasTip;
    f32 tipLength;
} Shot;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

extern s32 multiplayer_match_mode[1];
extern Hit trace_result;
extern vu0_q collision_hit_point;
extern vu0_q D_00242370;
extern vu0_q coll_normal;
extern Player *hero_pointers[];
extern s32 coll_sphere_push(vu0_q *, f32, s32, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern void up_vector_on_magnetic_surface(Player *, vu0_q *, vu0_q *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q dot_x(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return sum;
}

/* Moves a player's shot against the world: 0 for no hit, 1 when it bounces off, 2 when it stays at the place it hit. */
s32 projectile_collide_bounce(Shot *shot, s32 player) {
    vu0_q up, end;
    s32 result = 0;
    s32 hit, i;

    up_vector_on_magnetic_surface(hero_pointers[player], &shot->ignore->position, &up);
    if (shot->hasTip) {
        end = vu0_resize_at(&shot->ignore->axes[2], shot->tipLength);
        end = vu0_add_xyz(shot->position, end);
    } else {
        end = shot->position;
    }
    if (multiplayer_match_mode[0] == 1) {
        Player *owner = hero_pointers[player];

        player = -1;
        if (owner != NULL) {
            player = owner->id;
        }
        player_mobys_restore_collision_except(player);
    }
    if (coll_sphere_push(&end, shot->radius, shot->flags, shot->ignore)) {
        hit = 1;
    } else if (coll_test_line(&shot->normal, &shot->position, shot->flags, shot->ignore, 0)) {
        hit = 2;
    } else {
        hit = 0;
    }
    if (multiplayer_match_mode[0] == 1) {
        player_mobys_clear_collision();
    }
    shot->ignore = NULL;
    if (hit) {
        shot->material = collision_hit_material();
        if (trace_result.moby != NULL) {
            for (i = 0; i < shot->passCount; i++) {
                if (trace_result.moby->classId == shot->passes[i]) {
                    return 0;
                }
            }
            shot->ignore = trace_result.moby;
        }
        if (hit == 1) {
            shot->position = D_00242370;
        } else {
            shot->position = collision_hit_point;
        }
        shot->normal = vu0_scale_xyz(coll_normal, vu0_const_x(0x3A800000));
        shot->normal = unit_of(shot->normal);
        if (vu0_read_x(dot_x(up, shot->normal)) < shot->limit || (shot->ignore != NULL && shot->ignore->info->kind == 5 && shot->sticks)) {
            vu0_q along;

            shot->velocity = vector_reflect_off_plane(shot->velocity, shot->normal);
            result = 1;
            along = vu0_scale_xyz(shot->normal, vu0_float_x(vu0_read_x(dot_x(shot->velocity, shot->normal))));
            shot->velocity = vu0_add_xyz(vu0_sub_xyz(shot->velocity, along), vu0_scale_xyz(along, vu0_load_x(shot->bounce)));
        } else {
            result = 2;
            shot->position = collision_hit_point;
        }
    }
    return result;
}
