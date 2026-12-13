/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 95/480 (35 words differ).
 * First differing words at +0xF4, +0x100, +0x104, +0x108.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L41_00449918 nonmatching/pal/l41_battledome_tower/func_L41_00449918.c --diff
 */
#include "vu0.h"

extern s32 func_L41_00447588(s32);
extern f32 func_00454328(f32, f32);
extern void func_00476080(u8 *, f32, f32);
extern void func_00470FD0(u8 *);
extern void func_0047A158(u8 *, u8 *, s32, s32);

void func_L41_00449918(u8 *arg0) {
    u8 value0;
    u8 *ptr2;
    u8 *ptr3;
    u8 *ptr4;
    s32 value5;
    f32 scalar6;
    f32 scalar7;
    u8 value8;
    u8 value9;
    vu0_q vec13;
    vu0_q vec14;
    vu0_q vec15;
    s64 unit, step, lift;
    f32 factor;

    ptr3 = *(u8 **)(arg0 + 0xAC);
    ptr4 = *(u8 **)(ptr3 + 0x18);
    if (ptr4 != 0) {
        value5 = func_L41_00447588(*(s16 *)(ptr4 + 0xBC));
        if (value5 == 0) {
            scalar6 = func_00454328(*(f32 *)(ptr4 + 0xF0), -0.069813177f);
            *(f32 *)(ptr4 + 0xF0) = scalar6;
        } else {
            scalar7 = func_00454328(*(f32 *)(ptr4 + 0xF8), -0.069813177f);
            *(f32 *)(ptr4 + 0xF8) = scalar7;
        }
        if (*(s32 *)(ptr3) == 4) {
            if ((*(s16 *)(ptr3 + 0x76) < 50) != 0) {
                *(u8 *)(arg0 + 0x67) = 1;
            }
            value8 = *(u8 *)(arg0 + 0x67);
            value0 = value8;
        } else {
            value9 = *(u8 *)(arg0 + 0x67);
            value0 = value9;
        }
        if (value0 == 1) {
            func_00476080((ptr3 + 0x84), 0.0f, 0.120000005f);
        } else if (*(f32 *)(ptr3 + 0x84) < 1.0f) {
            func_00476080(ptr3 + 0x84, 1.0f, 0.120000005f);
        }
        unit = 0x3F800000;
        factor = 1.20000005f;
        ptr2 = *(u8 **)(ptr4 + 0x24);
        step = 0x3A800000;
        lift = 0x3ECCCCCD;
        scalar6 = *(f32 *)(ptr2 + 0x24) * factor;
        vec13 = vu0_scale_xyz(*(vu0_q *)ptr4, vu0_scalar(unit));
        vec13 = vu0_scale_xyz(vec13, vu0_scalar(step));
        scalar6 *= *(f32 *)(ptr3 + 0x84);
        scalar7 = 0.0009765625f;
        scalar7 *= vec_y(__builtin_pcpyud(vec13, vec13));
        vec14 = *(vu0_q *)(ptr4 + 0x10);
        *(f32 *)(ptr4 + 0x70) = scalar6;
        vec15 = vu0_add_z(vu0_copy(vu0_add_xyz(vec14, vu0_sub_xyz(*(vu0_q *)(arg0 + 0x10), vec13))),
                          vu0_from_float(scalar7));
        *(vu0_q *)(ptr4 + 0x10) = vec15;
        *(vu0_q *)(ptr4 + 0x10) = vu0_add_z(vec15, vu0_scalar(lift));
        func_00470FD0(ptr4);
        if (*(s16 *)(ptr4 + 0xBC) == 0x2106) {
            func_0047A158(ptr4, *(u8 **)(ptr3 + 0x1C), 1, 0);
            *(f32 *)(*(u8 **)(ptr3 + 0x1C) + 0xF0) = *(f32 *)(ptr4 + 0xF0);
            func_00470FD0(*(u8 **)(ptr3 + 0x1C));
        } else {
        }
    } else {
    }
}
