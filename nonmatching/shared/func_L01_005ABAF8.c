/* Not matching yet: SIZE ours 564 / disc 556 (tools/try_func.py func_L01_005ABAF8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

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
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q D_00242360;

/* Throws an object: keeps the speed and looks along the arc for the ground it will land on. */
s32 func_L01_005ABAF8(Object *o, vu0_q speed) {
    Info *info = func_004765F0(o);
    vu0_q next[1], last[1], flat[1];
    vu0_q start;
    f32 fall, up, height;
    s32 i;

    if (info == 0) {
        return 0;
    }
    up = vec_z(speed);
    fall = info->f24 * 0.00027777778f;
    info->f150 = speed;
    info->f100 = 0.0f;
    flat[0] = vu0_set_z(speed, vu0_const_x(0));
    height = fabs_asm(up * up / (fall + fall));
    start = vu0_add_xyz(o->f10, vu0_scale_xyz(speed, vu0_float_x(up / fall)));
    start = vu0_set_z(start, vu0_float_x(vec_z(o->f10) + height));
    last[0] = start;
    for (i = 1; i < 20; i++) {
        next[0] = vu0_add_xyz(start, vu0_scale_xyz(flat[0], vu0_float_x((f32)(i * 6))));
        next[0] = vu0_sub_z(next[0], vu0_float_x(info->f24 * 0.00027777778f * 0.5f * 36.0f * (f32)(i * i)));
        if (vec_z(next[0]) <= 0.0f) {
            break;
        }
        info->f36++;
        if (func_00441088(last, next, 0x12, o, 0)) {
            info->f100 = vu0_lane_z(D_00242360) + 0.3f;
            break;
        }
        last[0] = next[0];
    }
    info->f4 |= 0x1000;
    return 1;
}
