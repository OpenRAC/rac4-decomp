/* cflags: -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "vu0.h"

extern f32 D_L01_00221668[];
extern void func_00473A88(u8 *, u8, s32);

void func_L01_00448380(u8 *arg0, vu0_q arg1, s32 arg2) {
    union { vu0_q q; f32 x; } slot0;
    f32 scalar1;
    f32 scalar3;
    u8 *ptr4;
    f32 scalar5;

    vu0_q vu, v, a, u;
    scalar3 = D_L01_00221668[0];
    ptr4 = *(u8 **)(arg0 + 0xAC);
    vu = vu0_ones();
    v = *(vu0_q *)(ptr4 + 0x80);
    a = vu0_from_quad(arg1);
    u = vu0_mul(v, a);
    slot0.q = vu0_sum_xyz(u, vu);
    scalar5 = vec_x(slot0.q);
    if ((scalar5 <= scalar3) != 0) {
        *(u8 *)(ptr4 + 0x40) = 2;
        func_00473A88(arg0, 6, -1);
    } else {
        *(u8 *)(ptr4 + 0x40) = 0;
        *(f32 *)(ptr4 + 0x58) = 1.00300002f;
        if (arg2 != 0) {
            scalar1 = (scalar5 * 1.07000005f);
        } else {
            scalar1 = 1.0f;
        }
        *(f32 *)(ptr4 + 0x5C) = scalar1;
        func_00473A88(arg0, 8, -1);
    }
}
