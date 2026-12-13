/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 16/84 (4 words differ).
 * First differing words at +0x30, +0x34, +0x38, +0x3C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0058BE08 nonmatching/pal/shared/func_L01_0058BE08.c --diff
 */
#include "vu0.h"

extern u8 *func_0046FD88(u8 *, s32);

void func_L01_0058BE08(u8 *arg0, s32 arg1, u8 *arg2) {
    f32 scalar0;
    f32 scalar1;
    u8 *ptr2;
    vu0_q vec3;
    vu0_q vec4;

    scalar0 = *(f32 *)(arg0 + 0x70);
    scalar1 = (scalar0 * 0.0009765625f);
    ptr2 = func_0046FD88(arg0, arg1);
    vec3 = *(vu0_q *)(ptr2);
    vec4 = vu0_scale_f(vec3, scalar1);
    *(vu0_q *)(arg2) = vec4;
}
