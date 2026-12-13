/* cflags: -ffast-math */
/* PAL SCES_532.85 near miss. BYTES 40/348 (13 words differ).
 * First differing words at +0x84, +0x88, +0x8C, +0x90.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004E6BF0 nonmatching/pal/l01_dreadzone_station/func_L01_004E6BF0.c --diff
 */
#include "vu0.h"

extern f32 func_L01_004E6DB8(u8 *);
extern s32 D_0021DE40;
extern s32 func_00454480(s32, s32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_004767E0(u8 *, f32, u8 *, s32, f32, f32, f32);

void func_L01_004E6BF0(u8 *arg0) {
    s32 value0;
    s32 value1;
    s32 value2;
    s32 value3;
    u8 value4;
    u8 *ptr5;
    u8 value6;
    s32 value7;
    s32 value8;
    f32 scalar9;
    f32 scalar10;
    f32 scalar11;
    f32 scalar12;
    s32 value13;
    u8 value14;
    f32 scalar15;
    f32 scalar16;
    f32 scalar17;
    f32 scalar18;
    u8 *ptr19;
    f32 scalar20;
    u8 *ptr21;
    f32 scalar22;

    value4 = *(u8 *)(arg0 + 0x31);
    ptr5 = *(u8 **)(arg0 + 0xAC);
    if (value4 != 0) {
        func_L01_004E6DB8(arg0);
        value6 = *(u8 *)(arg0 + 0x20);
        if (value6 == 3) {
            value2 = 0xFF00FF00;
            value3 = 0x4F004F00;
        } else {
            if (value6 == 2) {
                value0 = 0xFF7FFF7F;
                value1 = 0x4F4F4F4F;
            } else {
                value0 = 0x4F0000FF;
                value1 = 0x1F00004F;
            }
            value2 = value0;
            value3 = value1;
        }
        value7 = D_0021DE40;
        value8 = (value7 % 50);
        scalar9 = (f32)(value8);
        scalar10 = (scalar9 / 25.0f);
        scalar11 = (1.0f - scalar10);
        scalar12 = __builtin_fabsf(scalar11);
        value13 = func_00454480(value2, value3, scalar12);
        value14 = *(u8 *)(arg0 + 0x20);
        *(s32 *)(arg0 + 0x60) = value13;
        if (value14 != 1) {
            scalar15 = *(f32 *)(arg0 + 0xF8);
            scalar16 = func_00454328(scalar15, 50.2654839f);
            scalar17 = func_L01_004E6DB8(arg0);
            scalar18 = func_00475FB0(0.0f, 1440.0f, scalar17);
            ptr19 = (arg0 + 0xF8);
            scalar20 = (scalar18 * 0.0174532924f);
            ptr21 = (ptr5 + 0xF0);
            scalar22 = (scalar20 * 0.0200000014f);
            func_004767E0(ptr19, scalar16, ptr21, -1, 0.0100530973f, 0.0100530973f, scalar22);
        }
    }
}
