/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct { s32 v[6]; } Colors;
typedef struct { u8 pad0[0x20]; f32 f20, f24, f28; } Light;
typedef struct { vu0_q position; u8 pad10[0x460]; } View;
typedef struct { u8 pad0[0x2CD0]; vu0_q view; } Owner;
typedef struct { u8 pad0[0x3C]; Owner *owner; } Vars;
typedef struct { u8 pad0[0xAC]; Vars *vars; u8 padB0[0x10]; vu0_q rows[3]; } Moby;

extern View cameras[];
extern s32 D_00223220[2];
extern Light D_L01_003A4AC0;
extern Colors D_L01_003B1BC0;
extern Colors D_L01_003B1BD8;

extern s32 func_L01_0067D0D8(Owner *);
extern vu0_q func_004784B8(f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern s32 func_00476DF8(s32, s32);
extern u8 *func_004927B8(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_00492AC8(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, f32);

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Spawns the visuals of a blast at pos: debris pieces, fireballs, a light and sparks,
   in amounts that depend on the detail level of the owner. */
void func_L01_003E8840(Moby *moby, vu0_q *pos) {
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
    pieces = func_L01_0067D0D8(owner) / 5 * 10;
    balls = func_L01_0067D0D8(owner) / 5 * 10;
    sparks = func_L01_0067D0D8(owner) / 5 * 25;
    if (pieces != 0) {
        sum = func_004784B8(1.0f);
        above = vu0_add_z(toCamera, vu0_float_x(distance * 0.5f));
        sum = vu0_resize_at_slot(&sum, distance / 5.0f * 0.020000001f);
        above = vu0_resize_at_slot(&above, (distance + distance) * 0.020000001f);
        sum = vu0_add_xyz(sum, above);
        sum = vector_limit_length(sum, 0.20000002f);
        sum = vu0_turn(sum, moby->rows);
        func_00414308(pos, &sum, func_00472E70(50, 75), 0, 0, 0);
        for (left = 0; left < 3; left++) {
            vu0_q velocity;
            f32 pitch = func_00472EB8(0.43633232f, 0.7853982f);
            f32 yaw = func_00472F70();
            f32 speed = func_00472EB8(13.0f, 20.0f);

            vu0_q direction = func_004FF8C0(D_00223220, speed * 0.020000001f, yaw, pitch);
            velocity = direction;
            velocity = vu0_turn(velocity, moby->rows);
            func_00414308(pos, &velocity, func_00472E70(50, 75), 1, 0, 0);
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
            f32 speed = func_00472EB8(8.0f, 10.0f) * 0.020000001f;

            start = D_L01_003B1BC0;
            end = D_L01_003B1BD8;
            from = &start.v[func_00472E40(6)];
            to = &end.v[func_00472E40(6)];
            life = func_00472E70(17, 33);
            func_004927B8(pos, &velocity, *from, *to, life, func_00472E70(42, 58), 0, 0, 600000.0f, speed * 1.5f);
        }
    }
    D_L01_003A4AC0.f24 = 13.0f;
    D_L01_003A4AC0.f28 = 13.0f;
    D_L01_003A4AC0.f20 = 13.0f;
    for (spark = 0; spark < sparks; spark++) {
        vu0_q velocity;
        f32 pitch = func_00472EB8(0.13962634f, 0.61086523f);
        f32 yaw = func_00472F70();
        f32 speed = func_00472EB8(16.0f, 30.0f);
        s32 color;
        s32 endColor;

        velocity = func_004FF8C0(D_00223220, speed * 0.020000001f, yaw, pitch);
        color = func_00476DF8(0x4F007FFF, 0);
        endColor = func_00476DF8(0x1F00007F, 0);
        velocity = vu0_turn(velocity, moby->rows);
        func_00492AC8(pos, &velocity, color, endColor, func_00472E70(50, 100) - 10, 1, -1, -1, 0, 40000.0f);
    }
}
