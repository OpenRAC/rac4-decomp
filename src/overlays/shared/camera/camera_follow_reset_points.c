/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    vu0_q pivot;
    vu0_q f60;
    vu0_q f70;
    vu0_q f80;
    vu0_q flat_velocity;
    vu0_q rise_velocity;
    vu0_q fB0;
    vu0_q fC0;
    f32 height;
} CameraLookPoint;

typedef struct {
    vu0_q f0;
    u8 pad10[0x50];
    CameraLookPoint leg;
    u8 pad140[0x40];
    vu0_q arm_offset;
    vu0_q smoothed_offset;
    u8 pad1A0[0x10];
    f32 arm_height;
    u8 pad1B4[0x7C];
    vu0_q f230;
    u8 pad240[0x20];
    s32 f260;
} CameraFollowData;

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x30];
    CameraFollowData *follow_data;
    u8 pad74[0x12];
    s16 kind;
    u8 pad88[0xC];
    s32 player_index;
} Camera;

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
void camera_follow_reset_points(Camera *camera) {
    if (camera->kind == 0) {
        HeroEntry *hero = &player_records[camera->player_index];
        CameraFollowData *follow = camera->follow_data;
        CameraLookPoint *look = &follow->leg;
        vu0_q down = vu0_scale_xyz(hero->axis, vu0_const_x(0xBF800000));
        vu0_q hero_position = hero->position;
        vu0_q step;
        vu0_q near;
        vu0_q away;
        f32 depth;

        look->f0 = hero_position;
        follow->leg.f60 = hero_position;
        depth = dot(hero_position, down);
        look->flat_velocity = vu0_zero_r();
        look->rise_velocity = vu0_zero_r();
        look->f10 = vu0_scale_xyz(down, vu0_float_x(depth));
        away = vu0_scale_xyz(down, vu0_load_x(look->height));
        look->fC0 = vu0_zero_r();
        near = vu0_scale_xyz(down, vu0_load_x(follow->arm_height));
        look->pivot = vu0_add_xyz(near, look->f0);
        look->fB0 = vu0_add_xyz(away, look->f0);
        follow->leg.f40 = follow->leg.fB0;
        step = vu0_sub_xyz(camera->position, look->pivot);
        follow->arm_offset = step;
        follow->smoothed_offset = step;
        follow->f0 = camera->position;
        follow->f230 = vu0_add_xyz(follow->leg.pivot, step);
        follow->f260 = 0;
    }
}
