/* cflags: -fno-schedule-insns */
#include "common.h"
#include "vu0.h"

extern s32 func_004534D0(u8 *);
extern void func_00473A88(u8 *, s32, s32);

s32 func_L01_00449C40(u8 *arg0) {
    u8 value0;
    s32 value1;
    u8 *ptr2;
    f32 scalar3;
    f32 scalar4;
    f32 scalar5;
    s32 value6;

    ptr2 = *(u8 **)(arg0 + 0xAC);
    if (*(u8 *)(ptr2 + 0x106) != 0) {
        return 0;
    }
    value0 = *(u8 *)(arg0 + 0x20);
    if (value0 == 2) {
        return 1;
    }
    scalar5 = 0.100000001f;
    scalar3 = *(f32 *)(ptr2 + 0xF4);
    scalar4 = *(f32 *)(arg0 + 0x18);
    if ((scalar5 < __builtin_fabsf((scalar4 - scalar3))) != 0) {
        value6 = func_004534D0((ptr2 + 0x120));
        if (value6 != 0) {
            func_00473A88(arg0, 2, -1);
        }
        value1 = 1;
    } else {
        value0 = 1;
        value1 = 0;
        *(u8 *)(ptr2 + 0x106) = value0;
    }
    return value1;
}
