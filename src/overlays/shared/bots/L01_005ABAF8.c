/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x24 - 8];
    f32 f24;
    u8 pad28[0x36 - 0x28];
    u16 f36;
    u8 pad38[0x100 - 0x38];
    f32 f100;
    u8 pad104[0x150 - 0x104];
    vu0_q f150;
} Info;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Object;

extern Info *func_004765F0(Object *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q D_00242360;

/* The part of a speed along the ground: its z is 0. */
static __inline__ void flatten(vu0_q *flat, vu0_q speed) {
    *flat = vu0_set_z(speed, vu0_const_x(0));
}

/* Throws an object: keeps the speed and looks along the arc for the ground it will land on. */
s32 func_L01_005ABAF8(Object *o, vu0_q speed) {
    Info *info = func_004765F0(o);
    vu0_q next[1], last[1];
    vu0_q start, flat, at;
    f32 fall, up, height, slide;
    s32 i;

    if (info == 0) {
        return 0;
    }
    info->f100 = 0.0f;
    info->f150 = speed;
    fall = info->f24 * 0.00027777778f;
    flatten(&flat, speed);
    up = vec_z(speed);
    slide = up / fall;
    height = fabs_asm((up * up) / (fall + fall));
    at = o->f10;
    start = vu0_add_xyz(at, vu0_scale_xyz(speed, vu0_float_x(slide)));
    start = vu0_set_z(start, vu0_float_x(vec_z(at) + height));
    last[0] = start;
    for (i = 1; i < 20; i++) {
        next[0] = vu0_add_xyz(start, vu0_scale_xyz(flat, vu0_float_x((f32)(i * 6))));
        next[0] = vu0_sub_z(next[0], vu0_float_x(info->f24 * 0.00027777778f * 0.5f * 36.0f * (f32)(i * i)));
        if (vec_z(next[0]) <= 0.0f) {
            break;
        }
        info->f36++;
        if (coll_test_line(last, next, 0x12, o, 0)) {
            info->f100 = vu0_lane_z(D_00242360) + 0.3f;
            break;
        }
        last[0] = next[0];
    }
    info->f4 |= 0x1000;
    return 1;
}
