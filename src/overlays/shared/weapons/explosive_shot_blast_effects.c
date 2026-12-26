/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { s32 v[6]; } Colors;
typedef struct { u8 pad0[0x20]; f32 f20, f24, f28; } ShotBlastLight;
typedef struct { vu0_q position; u8 pad10[0x460]; } View;
typedef struct { u8 pad0[0x2CD0]; vu0_q view; } Owner;
typedef struct { u8 pad0[0x3C]; Owner *owner; } Vars;
typedef struct { u8 pad0[0xAC]; Vars *vars; u8 padB0[0x10]; vu0_q rows[3]; } Moby;

extern View cameras[];
extern s32 D_002239D0[2];
extern ShotBlastLight explosive_shot_blast_light;
extern Colors explosive_shot_blast_start_colors;
extern Colors explosive_shot_blast_end_colors;

extern s32 player_update_effect_detail_rating(Owner *);
extern vu0_q vector_random_in_box(f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern s32 color_swap_channels(s32, s32);
extern u8 *particle_spawn_random_velocity(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32);
extern void particle_spawn_falling_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, f32);

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Spawns the visuals of a blast at pos: debris pieces, fireballs, a light and sparks,
   in amounts that depend on the detail level of the owner. */
void explosive_shot_blast_effects(Moby *moby, vu0_q *pos) {
    vu0_q toCamera;
    vu0_q sum;
    vu0_q above;
    Owner *owner;
    f32 distance;
    s32 i;
    s32 left;
    s32 spark;
    s32 pieces;
    s32 balls;
    s32 sparks;

    owner = moby->vars->owner;
    if (owner != NULL) {
        vu0_q from = *pos;
        toCamera = owner->view;
        toCamera = vu0_sub_xyz(toCamera, from);
    } else {
        vu0_q from = *pos;
        toCamera = vu0_sub_apart_xyz(cameras[0].position, from);
    }
    distance = length_of(toCamera);
    pieces = player_update_effect_detail_rating(owner) / 5 * 10;
    balls = player_update_effect_detail_rating(owner) / 5 * 10;
    sparks = player_update_effect_detail_rating(owner) / 5 * 25;
    if (pieces != 0) {
        sum = vector_random_in_box(1.0f);
        above = vu0_add_z(toCamera, vu0_float_x(distance * 0.5f));
        sum = vu0_resize_at_slot(&sum, distance / 5.0f * 0.016666668f);
        above = vu0_resize_at_slot(&above, (distance + distance) * 0.016666668f);
        sum = vu0_add_xyz(sum, above);
        sum = vector_limit_length(sum, 0.16666667f);
        sum = vu0_turn(sum, moby->rows);
        func_00414308(pos, &sum, rand_int(60, 90), 0, 0, 0);
        for (left = 0; left < 3; left++) {
            vu0_q velocity;
            f32 pitch = rand_range(0.43633232f, 0.7853982f);
            f32 yaw = rand_angle();
            f32 speed = rand_range(13.0f, 20.0f);

            vu0_q direction = vector_from_angles(D_002239D0, speed * 0.016666668f, yaw, pitch);
            velocity = direction;
            velocity = vu0_turn(velocity, moby->rows);
            func_00414308(pos, &velocity, rand_int(60, 90), 1, 0, 0);
        }
    }
    {
        vu0_q velocity;

        qzero_r(&velocity);
        for (i = 0; i < balls; i++) {
            Colors start;
            Colors end;
            s32 *from;
            s32 *to;
            s32 life;
            f32 speed = rand_range(8.0f, 10.0f) * 0.016666668f;

            start = explosive_shot_blast_start_colors;
            end = explosive_shot_blast_end_colors;
            from = &start.v[rand_below(6)];
            to = &end.v[rand_below(6)];
            life = rand_int(20, 40);
            particle_spawn_random_velocity(pos, &velocity, *from, *to, life, rand_int(50, 70), 0, 0, 600000.0f, speed * 1.5f);
        }
    }
    explosive_shot_blast_light.f24 = 13.0f;
    explosive_shot_blast_light.f28 = 13.0f;
    explosive_shot_blast_light.f20 = 13.0f;
    for (spark = 0; spark < sparks; spark++) {
        vu0_q velocity;
        f32 pitch = rand_range(0.13962634f, 0.61086523f);
        f32 yaw = rand_angle();
        f32 speed = rand_range(16.0f, 30.0f);
        s32 color;
        s32 endColor;

        velocity = vector_from_angles(D_002239D0, speed * 0.016666668f, yaw, pitch);
        color = color_swap_channels(0x4F007FFF, 0);
        endColor = color_swap_channels(0x1F00007F, 0);
        velocity = vu0_turn(velocity, moby->rows);
        particle_spawn_falling_spark(pos, &velocity, color, endColor, rand_int(60, 120) - 10, 1, -1, -1, 0, 40000.0f);
    }
}
