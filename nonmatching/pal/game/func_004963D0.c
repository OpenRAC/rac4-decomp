/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 8/200 (3 words differ).
 * First differing words at +0x2C, +0x40, +0x48.
 * Review the control flow and delay slots.
 * Reproduce with python3 tools/check_func.py --version pal func_004963D0 nonmatching/pal/game/func_004963D0.c --diff
 */
#include "vu0.h"

f32 func_004963D0(vu0_q arg0, vu0_q arg1, f32 f0) {
    union {
        vu0_q q;
        f32 x;
    } slot0;
    union {
        vu0_q q;
        f32 x;
    } slot1;
    u8 value2;
    f32 scalar3;
    vu0_q vec4;
    vu0_q vec5;

    if ((0.0f < f0) == 0) {
        goto block34;
    }
    if (__builtin_fabsf(vec_z(arg0) - vec_z(arg1)) < f0)
        value2 = 1;
    else
        value2 = 0;
    if (!value2) {
        goto block34;
    }
    vec4 = vu0_sub_xyz(arg0, arg1);
    slot1.q = vu0_sqrt_x(&slot0.q, vu0_sum_xy(vu0_mul(vec4, vec4)));
    scalar3 = vu0_read_x(slot1.q);
    goto block48;
block34:;
    vec5 = vu0_sub_xyz(arg0, arg1);
    slot1.q = vu0_sqrt_x(&slot0.q, vu0_sum_scheduled_xyz(vu0_mul(vec5, vec5), vu0_ones()));
    scalar3 = vu0_read_x(slot1.q);
block48:;
    return scalar3;
}
