/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 -fno-gcse */
#include "common.h"
#include "vu0.h"

typedef union Grav {
    vu0_q q;
    f32 f[4];
} Grav;

extern s32 D_0021DE98;
extern s32 D_L00_00222680[2];
extern f32 D_L00_002226A0;
extern void func_004915B0(void *);
extern f32 func_L00_005F2D38(vu0_q);

static inline s32 outside(vu0_q p, f32 floor) {
    return vec_z(p) < floor || vec_x(p) < 0.0f || vec_y(p) < 0.0f || vec_x(p) > 1024.0f || vec_y(p) > 1024.0f;
}

static inline s32 below(f32 a, f32 b) {
    return a < b;
}

static inline s32 changed(s32 x, s32 at_x, s32 y, vu0_q p) {
    return x != at_x || y != (s32)vec_y(p);
}

/* Move a falling particle by its velocity and gravity; free it below its floor or off the map. */
void func_L00_0060BD28(u8 *e) {
    f32 floor = vu0_lane_w(*(vu0_q *)(e + 0x30));
    vu0_q *vel = (vu0_q *)(e + 0x30);
    vu0_q step, old, next;
    Grav *gravity;
    s32 x, y;
    f32 h;

    if (D_0021DE98 == 0xF) {
        if (!(u8)below(*(f32 *)(e + 0x18), floor)) goto body;
        goto remove;
    } else if ((u8)outside(*(vu0_q *)(e + 0x10), floor)) {
        goto remove;
    }
body:
    step = vu0_add_xyz(*vel, *(vu0_q *)D_L00_00222680);
    gravity = (Grav *)D_L00_00222680;
    old = *(vu0_q *)(e + 0x20);
    x = (s32)vec_x(old);
    y = (s32)vec_y(old);
    next = vu0_add_xyz(old, step);
    *(vu0_q *)(e + 0x20) = next;
    *(vu0_q *)(e + 0x10) = vu0_add_xyz(*(vu0_q *)(e + 0x10), step);
    if (*(s16 *)(e + 0xA) != 2) {
        s32 at_x = (s32)vec_x(*(vu0_q *)(e + 0x20));
        vu0_q spot = *(vu0_q *)(e + 0x20);

        if ((u8)changed(x, at_x, y, spot)) {
            h = func_L00_005F2D38(spot);
            floor = h > D_L00_002226A0 ? h : D_L00_002226A0;
            if ((u8)below(*(f32 *)(e + 0x28), floor)) {
            remove:
                func_004915B0(e);
                return;
            }
        }
    }
    *vel = vu0_sub_z(*vel, vu0_const_x(0x3B807358));
    *vel = vu0_set_w(*vel, vu0_w_float(floor + gravity->f[2]));
}
