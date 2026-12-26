/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0_fixed.h"
#include "vu0_zero.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Object Object;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0xD0 - 0xB0];
    vu0_q fD0;
    u8 padE0[0x204 - 0xE0];
    f32 radius;
    u8 pad208[0x250 - 0x208];
    vu0_q f250;
    vu0_q f260;
    vu0_q down;
    vu0_q ground_position;
    vu0_q previous_ground_position;
    vu0_q f2A0;
    f32 f2B0[2];
    f32 f2B8[2];
    f32 f2C0[2];
    f32 ground_height;
    f32 height_above_ground;
    f32 f2D0;
    f32 f2D4;
    f32 f2D8;
    f32 f2DC;
    f32 water_height;
    f32 f2E4;
    s32 f2E8;
    Object *f2EC;
    s32 f2F0;
    u8 pad2F4[0x2FA - 0x2F4];
    s16 f2FA;
    s16 f2FC;
    s16 airborne_frames;
    u8 pad300[0x420 - 0x300];
    s16 invulnerable_timer;
    u8 pad422[0x430 - 0x422];
    s16 surface_command;
    u8 pad432[0x43B - 0x432];
    u8 footstep_surface;
    u8 pad43C[0x630 - 0x43C];
    Object *last_ground_moby;
    u8 pad634[0x1D0C - 0x634];
    u8 jump_landed_frames;
    u8 pad1D0D[0x1F70 - 0x1D0D];
    s32 f1F70;
    u8 pad1F74[0x25C4 - 0x1F74];
    f32 time_scale;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 gravity_mode;
    u8 pad265A[0x266D - 0x265A];
    u8 is_local;
    u8 pad266E[0x2E08 - 0x266E];
    f32 stick_amount;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    Object *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
    u8 pad2F14[0x2F5C - 0x2F14];
    s32 camera_visibility;
} Hero;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Body;

typedef struct {
    u8 pad0[0x3C];
    s32 f3C;
} Collision;

typedef struct {
    u8 pad0[0x18];
    Object *moby;
    s32 f1C;
    vu0_q point;
    u8 pad30[0x10];
    vu0_q normal;
} CollisionHit;

extern s32 is_online_game;
extern s32 target_frame_rate_l00;
extern s32 game_frame_count;
extern struct {
    s32 v;
} D_0021EEA8;
extern u8 D_L00_00220577[1];
extern CollisionHit coll_hit;

extern s32 func_00516810(Hero *);
extern void hero_get_probe_line(Hero *, vu0_q *, vu0_q *, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Object *, s32);
extern s32 func_00445AE0(void);
extern s32 collision_hit_material(void);
extern f32 water_surface_height(vu0_q, vu0_q *);
extern s32 moby_is_crate(Object *);
extern Body *moby_get_damage_vars_pal(Object *);
extern Collision *moby_pvar_header_word08(Object *);
extern f32 func_0047B7E8(vu0_q);
extern f32 hero_get_slope_angle(Hero *, const vu0_q *);
extern f32 math_atan2_pal(f32, f32);
extern s32 hero_had_recent_action(Hero *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void hero_get_local_angles(Hero *, vu0_q *, f32 *);
extern void object_offset_point_polar(Hero *, vu0_q *, f32, f32, f32, s32);

/* The way from one point to another. */
static __inline__ vu0_q way_to(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* The distance between two points in the x lane. */
static __inline__ vu0_q distance_x(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(way_to(from, to));

    return vu0_sqrt_into(vu0_sum_lo_xyz(squares, vu0_ones()), saved, squares);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(const vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    return r;
}

/* The height of a point where the ground is round. */
static __inline__ f32 round_height(const vu0_q *v) {
    return func_0047B7E8(*v);
}

/* Moves a point to a height. */
static __inline__ void set_height(vu0_q *v, f32 height) {
    *v = vu0_set_z(*v, vu0_float_x(height));
}

/* Whether a is lower than b. */
static __inline__ s32 is_below(f32 a, f32 b) {
    s32 below = a < b;

    return (u8)below;
}

/* The height of a point. */
static __inline__ f32 height_of(const vu0_q *v) {
    return vu0_lane_z(*(const vu0_q *)v);
}

/* The height of a point over the ground. */
static __inline__ f32 height_above(const vu0_q *v, f32 ground) {
    return vu0_lane_z(*(const vu0_q *)v) - ground;
}

/* Whether a is higher than b. */
static __inline__ s32 is_above(f32 a, f32 b) {
    s32 above = a > b;

    return (u8)above;
}

/* The up axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q saved[1];

    saved[0] = vu0_rotated_axis();
    return saved[0];
}


/* Finds the ground under the hero with a line cast along his up axis, and records its height, distance, normal and
 * slope, the water level and the object he stands on. Then updates the air and ground frame counts, sets the down
 * direction and probes both sides of him for height and tilt. Skipped on every other frame while he is in the air. */
void hero_update_ground_probe(Hero *hero, s32 force) {
    vu0_q start;
    vu0_q end;
    vu0_q left;
    vu0_q right;
    vu0_q normal;
    vu0_q down;
    f32 height;
    f32 side;
    f32 low;
    f32 depth;
    s32 i;

    if (is_online_game == 1 && force == 0) {
        if ((hero->is_local == 0 || -0.1f < hero->f2D4 || target_frame_rate_l00 == 0x1E) &&
            hero->player_index % 2 == game_frame_count % 2 && (hero->state != 2 || 0.5f < hero->stick_amount) && hero->state != 3 &&
            hero->gravity_mode != 1 && (hero->camera_visibility != -1 || D_L00_00220577[0] == 0)) {
            return;
        }
    }
    if (is_online_game == 0 && force == 0 && -0.1f < hero->f2D4 && hero->player_index % 2 == game_frame_count % 2 &&
        (hero->state != 2 || 0.5f < hero->stick_amount) && hero->state != 3 && hero->gravity_mode != 1 && hero->f2EC == 0) {
        return;
    }
    hero->airborne_frames = hero->airborne_frames + hero->time_scale;
    hero->f2FC = hero->f2FC + hero->time_scale;
    hero->f250 = up_axis();
    hero->height_above_ground = 32.0f;
    hero->f2D0 = 0.0f;
    hero->ground_height = 0.0f;
    qzero_r(&hero->ground_position);
    hero->f2FA = 0;
    hero->f2EC = 0;
    if (hero->f2E8 != 0) {
        hero->f2E8 = hero->f2E8 + hero->time_scale;
    }
    { s32 single = 1;
    height = hero->radius * 2.2f;
    if (hero->state_type == 2) {
        height = hero->radius * 2.9f;
    }
    if (is_online_game != single && func_00516810(hero) != 0) {
        height = 0.0f;
    }
    }
    depth = -48.0f;
    if (is_online_game == 1) {
        depth = -20.0f;
    }
    hero_get_probe_line(hero, &start, &end, 1, height, depth);
    if (coll_test_line(&start, &end, 2, hero->moby, 0) == 0) {
        goto end;
    }
    hero->footstep_surface = func_00445AE0();
    if (coll_hit.moby != 0) {
        hero->footstep_surface = 0;
    }
    hero->surface_command = collision_hit_material();
    if (hero->surface_command == 0) {
        hero->water_height = water_surface_height(coll_hit.point, &hero->f260);
        if (is_below(vu0_lane_z(hero->position), hero->water_height)) {
            hero->f2E8 = hero->f2E8 > 0 ? hero->f2E8 : 1;
        }
        if (coll_test_line(&start, &end, 0x24, hero->moby, 0) == 0) {
            goto end;
        }
        hero->footstep_surface = func_00445AE0();
    }
    if (hero->surface_command == 13) {
        hero->water_height = height_of(&coll_hit.point);
        set_height(&start, height_of(&coll_hit.point) - 0.01f);
        if (coll_test_line(&start, &end, 4, hero->moby, 0) == 0) {
            goto end;
        }
    }
    if (hero->surface_command == 3) {
        hero->f2E4 = height_of(&coll_hit.point);
        set_height(&start, height_of(&coll_hit.point) - 0.01f);
        if (coll_test_line(&start, &end, 4, hero->moby, 0) == 0) {
            goto end;
        }
    }
    if (hero->surface_command == 11) {
        hero->f2E4 = height_of(&coll_hit.point);
    } else if (hero->surface_command == 1 && hero->state == 0x7B) {
    } else if (hero->surface_command == 4) {
        hero->f2E4 = height_of(&coll_hit.point);
    } else {
        if (coll_hit.moby != 0) {
            Body *body;
            Collision *collision;

            if (moby_is_crate(coll_hit.moby)) {
                hero->f2FA = 1;
            }
            body = moby_get_damage_vars_pal(coll_hit.moby);
            if (body != 0 && (body->f10 & 8)) {
                hero->f2FA = 1;
            }
            collision = moby_pvar_header_word08(coll_hit.moby);
            if (collision != 0 && (collision->f3C & 8)) {
                hero->f2FA = 1;
            }
        }
        if (coll_hit.f1C > 0) {
            hero->ground_position = coll_hit.point;
            hero->ground_height = height_of(&coll_hit.point);
            if (D_0021EEA8.v) {
                hero->ground_height = func_0047B7E8(coll_hit.point);
            }
            vu0_store_x(&hero->height_above_ground, distance_x(hero->ground_position, hero->position));
            hero->f2EC = coll_hit.moby;
            hero->f250 = unit_of(&coll_hit.normal);
            { const vu0_q *up = &coll_hit.normal;
            hero->f2D0 = hero_get_slope_angle(hero, up);
            hero->f2DC = math_atan2_pal(vec_x(*up), vec_y(*up));
}            if (0.0f < dot(way_to(hero->position, hero->ground_position), hero->f250)) {
                hero->height_above_ground = -hero->height_above_ground;
            }
            if (hero->height_above_ground < 0.02f) {
                hero->f2FC = 0;
                if (hero->f2D0 <= 0.87266463f || hero->gravity_mode != 0) {
                    hero->airborne_frames = 0;
                    hero->last_ground_moby = coll_hit.moby;
                }
            }
        }
    }
end:
    if (is_above(vu0_lane_z(hero->position), hero->water_height)) {
        hero->f2E8 = 0;
    }
    if (hero->surface_command == 4 && hero->airborne_frames == 0) {
        hero->airborne_frames = hero->time_scale + hero->airborne_frames;
    }
    if (hero->airborne_frames != 0) {
        hero->f2F0 = 0;
    } else {
        hero->f2F0 = hero->f2F0 + hero->time_scale;
        hero->previous_ground_position = hero->ground_position;
        if (hero_had_recent_action(hero, 0x38, 0x64) == 0 || hero->invulnerable_timer != 0) {
            hero->f1F70 = 0;
        }
    }
    down = vu0_zero_kept();
    hero->down = down;
    switch (hero->gravity_mode) {
    case 0:
        hero->down = vu0_set_z(down, vu0_const_x(0xBF800000));
        break;
    case 1:
        low = 0.0f;
        if (((f32 *)&hero->f2A0)[3] != low) {
            math_approach(&((f32 *)&hero->f2A0)[3], low, 1.0f);
            hero->down = hero->f2A0;
            hero->f250 = vu0_scale_xyz(hero->f2A0, vu0_const_x(0xBF800000));
        } else {
            hero->down = hero->f250;
            hero->down = vu0_scale_xyz(hero->down, vu0_const_x(0xBF800000));
        }
        break;
    case 2:
        side = -1.0f;
        if (0.0f < vec_w(hero->fD0)) {
            side = 1.0f;
        }
        hero->down = vu0_sub_xyz(hero->fD0, hero->position);
        hero->down = vu0_resize_at(&hero->down, side);
        break;
    }
    hero->f2D4 = 0.0f;
    hero->f2D8 = 0.0f;
    hero->f2C0[0] = 0.0f;
    hero->f2C0[1] = 0.0f;
    hero->f2B8[0] = 0.0f;
    hero->f2B8[1] = 0.0f;
    hero->f2B0[0] = 0.0f;
    hero->f2B0[1] = 0.0f;
    if (hero->is_local == 0 && (hero->player_index & 7) != (game_frame_count & 7)) {
        return;
    }
    if (!(hero->height_above_ground < 0.25f)) {
        return;
    }
    if (hero->state_type == 0 || hero->state_type == 12 || hero->state_type == 9 || hero->state_type == 7 ||
        (hero->state_type == 4 && hero->jump_landed_frames != 0) || hero->state_type == 1) {
        f32 tilt[2];

        hero_get_local_angles(hero, &hero->f250, tilt);
        if (-0.7853982f < tilt[1] && tilt[1] < 0.7853982f) {
            hero->f2D4 = tilt[1];
        }
        if (-0.7853982f < tilt[0] && tilt[0] < 0.7853982f) {
            hero->f2D8 = tilt[0];
        }
        for (i = 0; i < 2; i++) {
            f32 side_tilt[2];
            f32 yaw = 1.5707964f;

            if (i == 1) {
                yaw = -yaw;
            }
            object_offset_point_polar(hero, &left, 0.2f, yaw, 0.45f, 1);
            object_offset_point_polar(hero, &right, 0.2f, yaw, -0.45f, 1);
            if (coll_test_line(&left, &right, 0x22, hero->moby, 0) != 0) {
                if (D_0021EEA8.v) {
                    hero->f2B0[i] = round_height(&coll_hit.point) - round_height(&hero->ground_position);
                } else {
                    hero->f2B0[i] = height_above(&coll_hit.point, hero->ground_height);
                }
                if (0.4f < fabs_asm(hero->f2B0[i])) {
                    hero->f2B0[i] = 0.0f;
                }
                normal = unit_of(&coll_hit.normal);
                hero_get_local_angles(hero, &normal, side_tilt);
                if (-0.7853982f < side_tilt[1] && side_tilt[1] < 0.7853982f) {
                    hero->f2B8[i] = side_tilt[1];
                }
                if (-0.7853982f < side_tilt[0] && side_tilt[0] < 0.7853982f) {
                    hero->f2C0[i] = side_tilt[0];
                }
            } else {
                hero->f2B0[i] = 0.0f;
                hero->f2B8[i] = hero->f2D4;
                hero->f2C0[i] = hero->f2D8;
            }
        }
    }
}
