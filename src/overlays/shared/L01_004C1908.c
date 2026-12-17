/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"

extern void func_L01_00592CD0(u8 *, u8 *, s32, f32);
extern void func_L00_005A7230(u8 *, s32, u8 *, u8 *, f32);
extern void func_00473A88(u8 *, s32, s32);

s32 func_L01_004C1908(u8 *arg0, s32 arg1) {
    u8 scratch[0x40] __attribute__((aligned(16)));
    u8 *ptr1;
    u8 *ptr2;
    s32 value3;
    vu0_q vec4;
    vu0_q vec5;
    u8 value6;
    f32 scalar7;

    ptr1 = *(u8 **)(arg0 + 0xAC);
    if (arg1 == 4) {
        ptr2 = (scratch + 0x30);
        *(vu0_q *)(scratch + 0x30) = *(vu0_q *)(arg0 + 0x10);
        value3 = *(s32 *)(ptr1 + 0x35C);
        vec4 = vu0_scalar(value3);
        vec5 = vu0_add_z(*(vu0_q *)(scratch + 0x30), vec4);
        *(vu0_q *)(scratch + 0x30) = vec5;
        value6 = *(u8 *)(ptr1 + 0x350);
        scalar7 = (f32)(value6);
        func_L01_00592CD0(scratch, arg0, 0x801, scalar7);
        func_L00_005A7230(ptr2, 0, arg0, scratch, 3.0f);
        func_00473A88(arg0, 13, -1);
    }
    return 1;
}
