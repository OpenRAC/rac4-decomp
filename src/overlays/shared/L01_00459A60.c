/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

extern s32 func_L01_0045BFB0(void *);
extern s32 func_L01_0045C038(void *);
extern s32 func_L01_0045C0A0(void *);
extern s32 func_0048EB48(u16);
extern s32 func_L01_0045C078(void);
extern void func_00473A88(void *, s32, s32);
extern void func_L01_005D4C40(void *, void *, void *, s32, f32, s32);
extern s32 D_00297680[];

/* The squared length of a vector on the ground plane. */
static __inline__ f32 length_squared(vu0_q v, vu0_q *saved) {
    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vec_x(saved[0]);
}

/* The vector from b to a. */
static __inline__ vu0_q difference(vu0_q a, vu0_q b) { return vu0_sub_xyz(a, b); }
/* Starts the pickup or jump-at-target action of an object when its flags allow it. */
void func_L01_00459A60(u8 *object) {
    u8 *linked = *(u8 **)(object + 0xAC);
    vu0_q target;
    vu0_q delta;
    vu0_q held[1];
    s32 value;
    s32 index;

    if (object[0x69] == 6) return;
    if (func_L01_0045C078() != 0) return;
    if (func_L01_0045C0A0(object) != 0) return;
    if (linked[0x614] != 0) return;
    if (func_L01_0045C038(object) != 0) return;
    value = *(s32 *)(linked + 0x3D0);
    if ((value & 4) != 0) {
        if (func_L01_0045BFB0(object) != 0) func_00473A88(object, 0xB, 6);
        return;
    }
    if ((value & 1) == 0) return;
    index = func_0048EB48(*(u16 *)(linked + 0x3DC));
    value = D_00297680[index];
    *(s32 *)(linked + 0x5F8) = value;
    func_L01_005D4C40(&target, object + 0x10, linked + 0x3A0, value, 0.0f, 0);
    delta = difference(*(vu0_q *)(object + 0x10), target);
    if (length_squared(delta, held) < *(f32 *)(linked + 0x3E4) * *(f32 *)(linked + 0x3E4)) {
        func_00473A88(object, 0xE, 6);
    } else {
        vu0_q step = vu0_resize_xy(&delta, *(f32 *)(linked + 0x3E4));
        *(vu0_q *)(linked + 0x5A0) = vu0_add_xyz(target, step);
        func_00473A88(object, 0xD, 6);
    }
}
