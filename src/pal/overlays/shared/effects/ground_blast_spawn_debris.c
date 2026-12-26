/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct { s32 v[6]; } Colors;
typedef struct { u8 pad0[0x20]; f32 f20, f24, f28; } Light;
typedef struct { vu0_q position; u8 pad10[0x460]; } View;
typedef struct Owner Owner;
typedef struct { u8 pad0[0x4C]; s32 (*view)(Owner *); } OwnerType;
struct Owner { u8 pad0[0x14]; OwnerType *type; };
typedef struct { u8 pad0[0x40]; Owner *owner; } Vars;
typedef struct { u8 pad0[0xAC]; Vars *vars; u8 padB0[0x10]; vu0_q rows[3]; } Moby;

extern View cameras[];
extern s32 D_00223220[2];
extern Light D_L01_003AB200;
extern Colors ground_blast_debris_start_colors;
extern Colors ground_blast_debris_end_colors;

extern vu0_q vector_random_in_box(f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern s32 color_swap_channels_pal(s32, s32);
extern u8 *particle_spawn_random_velocity(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32);
extern void particle_spawn_falling_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Spawns the visuals of a blast at pos: debris pieces, fireballs, a light and sparks. */
void ground_blast_spawn_debris(Moby *moby, vu0_q *pos) {
    vu0_q toCamera;
    vu0_q sum;
    Owner *owner;
    f32 distance;
    s32 i;
    s32 left;
    s32 pieces = 10;
    s32 balls = 10;
    s32 sparks = 25;

    owner = moby->vars->owner;
    if (owner != NULL) {
        vu0_q origin = *pos;
        s32 index = owner->type->view(owner);

        toCamera = vu0_sub_xyz(cameras[index].position, origin);
    } else {
        toCamera = vu0_sub_xyz(cameras[0].position, *pos);
    }
    distance = length_of(toCamera);
    sum = vector_random_in_box(1.0f);
    toCamera = vu0_add_z(toCamera, vu0_float_x(distance * 0.5f));
    sum = vu0_resize_at_slot(&sum, distance / 5.0f * 0.020000001f);
    toCamera = vu0_resize_at_slot(&toCamera, (distance + distance) * 0.020000001f);
    sum = vu0_add_xyz(sum, toCamera);
    sum = vector_limit_length(sum, 0.20000002f);
    sum = vu0_turn(sum, moby->rows);
    func_00414308(pos, &sum, rand_int_pal(50, 75), 0, 0, 0);
    pieces--;
    for (left = 0; left < pieces; left++) {
        vu0_q velocity;
        f32 pitch = rand_range_pal(0.43633232f, 0.7853982f);
        f32 yaw = rand_angle_pal();
        f32 speed = rand_range_pal(13.0f, 20.0f);

        vu0_q direction = vector_from_angles_pal(D_00223220, speed * 0.020000001f, yaw, pitch);
        velocity = direction;
        velocity = vu0_turn(velocity, moby->rows);
        func_00414308(pos, &velocity, rand_int_pal(50, 75), 1, 0, 0);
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
            f32 speed = rand_range_pal(8.0f, 10.0f) * 0.020000001f;

            start = ground_blast_debris_start_colors;
            end = ground_blast_debris_end_colors;
            from = &start.v[rand_below_pal(6)];
            to = &end.v[rand_below_pal(6)];
            life = rand_int_pal(17, 33);
            particle_spawn_random_velocity(pos, &velocity, *from, *to, life, rand_int_pal(42, 58), 0, 0, 600000.0f, speed * 1.5f);
        }
    }
    D_L01_003AB200.f24 = 13.0f;
    D_L01_003AB200.f28 = 13.0f;
    D_L01_003AB200.f20 = 13.0f;
    for (i = 0; i < sparks; i++) {
        vu0_q velocity;
        f32 pitch = rand_range_pal(0.13962634f, 0.61086523f);
        f32 yaw = rand_angle_pal();
        f32 speed = rand_range_pal(16.0f, 30.0f);
        s32 color;
        s32 endColor;

        velocity = vector_from_angles_pal(D_00223220, speed * 0.020000001f, yaw, pitch);
        color = color_swap_channels_pal(0x4F007FFF, 0);
        endColor = color_swap_channels_pal(0x1F00007F, 0);
        velocity = vu0_turn(velocity, moby->rows);
        particle_spawn_falling_spark(pos, &velocity, color, endColor, rand_int_pal(50, 100) - 10, 1, -1, -1, 0, 40000.0f);
    }
}
