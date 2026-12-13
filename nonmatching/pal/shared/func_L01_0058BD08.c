/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 8/112 (2 words differ).
 * First differing words at +0x30, +0x34.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0058BD08 nonmatching/pal/shared/func_L01_0058BD08.c --diff
 */
#include "vu0.h"

extern u8 *func_0046FDD0(u8 *, s32);

void func_L01_0058BD08(u8 *arg0, s32 arg1, u8 *arg2) {
    s64 bits;
    f32 scalar0;
    f32 scalar1;
    u8 *ptr2;
    vu0_q vec3;
    vu0_q vec4;
    vu0_q vec5;
    vu0_q vec6;
    vu0_q vec7;
    vu0_q vec8;

    scalar0 = *(f32 *)(arg0 + 0x70);
    scalar1 = (scalar0 * 0.0009765625f);
    ptr2 = func_0046FDD0(arg0, arg1);
    bits = vu0_bits(scalar1);
    vec3 = *(vu0_q *)(ptr2);
    *(vu0_q *)(arg2) = vec3;
    vec5 = *(vu0_q *)(ptr2 + 0x10);
    *(vu0_q *)(arg2 + 0x10) = vec5;
    vec4 = vu0_scalar(bits);
    vec6 = *(vu0_q *)(ptr2 + 0x20);
    *(vu0_q *)(arg2 + 0x20) = vec6;
    vec7 = *(vu0_q *)(ptr2 + 0x30);
    *(vu0_q *)(arg2 + 0x30) = vec7;
    vec8 = vu0_scale_xyz(vec7, vec4);
    *(vu0_q *)(arg2 + 0x30) = vec8;
}
