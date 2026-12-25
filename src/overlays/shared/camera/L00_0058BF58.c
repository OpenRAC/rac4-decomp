/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/level_00.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
    vu0_q f60;
    vu0_q f70;
    vu0_q f80;
    vu0_q f90;
    vu0_q fA0;
    vu0_q fB0;
    vu0_q fC0;
    f32 fD0;
} LookPoint;

typedef struct {
    vu0_q f0;
    u8 pad10[0x50];
    LookPoint leg;
    u8 pad140[0x40];
    vu0_q f180;
    vu0_q f190;
    u8 pad1A0[0x10];
    f32 f1B0;
    u8 pad1B4[0x7C];
    vu0_q f230;
    u8 pad240[0x20];
    s32 f260;
} FollowData;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x30];
    FollowData *body;
    u8 pad74[0x12];
    s16 f86;
    u8 pad88[0xC];
    s32 f94;
} FollowCamera;

typedef struct {
    u8 pad0[0x40];
    vu0_q position;
    u8 pad50[0x30];
    vu0_q axis;
    u8 pad90[0x3E0];
} HeroEntry;

extern HeroEntry player_records[];

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* When the camera field at 0x86 is zero, rebuilds the follow data look points along the player's
   up axis from the player position and shifts the stored arm points by the same step. */
void func_L00_0058BF58(FollowCamera *camera) {
    if (camera->f86 == 0) {
        HeroEntry *hero = &player_records[camera->f94];
        FollowData *follow = camera->body;
        LookPoint *look = &follow->leg;
        vu0_q down = vu0_scale_xyz(hero->axis, vu0_const_x(0xBF800000));
        vu0_q hero_position = hero->position;
        vu0_q step;
        vu0_q near;
        vu0_q away;
        f32 depth;

        look->f0 = hero_position;
        follow->leg.f60 = hero_position;
        depth = dot(hero_position, down);
        look->f90 = vu0_zero_r();
        look->fA0 = vu0_zero_r();
        look->f10 = vu0_scale_xyz(down, vu0_float_x(depth));
        away = vu0_scale_xyz(down, vu0_load_x(look->fD0));
        look->fC0 = vu0_zero_r();
        near = vu0_scale_xyz(down, vu0_load_x(follow->f1B0));
        look->f50 = vu0_add_xyz(near, look->f0);
        look->fB0 = vu0_add_xyz(away, look->f0);
        follow->leg.f40 = follow->leg.fB0;
        step = vu0_sub_xyz(camera->f30, look->f50);
        follow->f180 = step;
        follow->f190 = step;
        follow->f0 = camera->f30;
        follow->f230 = vu0_add_xyz(follow->leg.f50, step);
        follow->f260 = 0;
    }
}
