/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"

#include "vu0.h"

extern s32 func_004534D0(u8 *);
extern void func_00473A88(u8 *, s32, s32);

s32 func_L01_00449D80(u8 *arg0) {
    u8 value0;
    s32 value1;
    u8 *ptr2;
    f32 scalar3;
    f32 scalar4;
    f32 scalar5;
    f32 scalar6;
    s32 value7;

    ptr2 = *(u8 **)(arg0 + 0xAC);
    if (*(u8 *)(ptr2 + 0x106) != 0) {
        return 0;
    }
    value0 = *(u8 *)(arg0 + 0x20);
    if (value0 == 4) {
        return 1;
    }
    scalar3 = *(f32 *)(ptr2 + 0xF8);
    scalar4 = *(f32 *)(arg0 + 0x18);
    scalar5 = 3.0f;
    scalar6 = 0.100000001f;
    if ((scalar6 < __builtin_fabsf((scalar4 - (scalar3 - scalar5)))) != 0) {
        value7 = func_004534D0((ptr2 + 0x120));
        if (value7 != 0) {
            func_00473A88(arg0, 4, -1);
        }
        value1 = 1;
    } else {
        value0 = 1;
        value1 = 0;
        *(u8 *)(ptr2 + 0x106) = value0;
    }
    return value1;
}
