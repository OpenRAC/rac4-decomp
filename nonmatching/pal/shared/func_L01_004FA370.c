/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 11/128 (5 words differ).
 * First differing words at +0x18, +0x68, +0x6C, +0x70.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004FA370 nonmatching/pal/shared/func_L01_004FA370.c --diff
 */
#include "vu0.h"

void func_L01_004FA370(u8 *arg0, u8 *arg1, s32 arg2, vu0_q arg3) {
    f32 scalar0;
    f32 scalar1;
    s32 value2;
    u8 *ptr3;
    f32 scalar4;
    f32 scalar5;
    f32 scalar6;
    f32 scalar7;
    u8 value8;
    f32 scalar9;
    f32 scalar10;
    f32 scalar11;
    f32 scalar12;
    u8 *ptr13;
    vu0_q vec14;

    scalar1 = *(f32 *)(arg1 + 0x14);
    value2 = (arg2 << 6);
    ptr3 = (u8 *)((u32)value2 + (u32)arg1);
    scalar4 = *(f32 *)(arg1 + 0x18);
    scalar5 = (1.0f - scalar1);
    scalar6 = *(f32 *)(arg1 + 0x8);
    scalar7 = (scalar5 * scalar4);
    value8 = *(u8 *)(arg0 + 0x20);
    scalar9 = (scalar7 * scalar6);
    scalar10 = (scalar9 / 10.0f);
    scalar11 = (scalar10 * 5.41666651f);
    if (value8 == 1) {
        scalar12 = (scalar11 * scalar4);
        scalar0 = scalar12;
    } else {
        scalar0 = scalar11;
    }
    ptr13 = (arg1 + arg2);
    vec14 = vu0_scale_f(arg3, scalar0);
    *(vu0_q *)(ptr3 + 0xF0) = vec14;
    *(u8 *)(ptr13 + 0x4C) = 1;
}
