/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -ffast-math @divpad */
/* PAL SCES_532.85 near miss. BYTES 17/92 (10 words differ).
 * First differing words at +0x0, +0x8, +0x14, +0x1C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L10_004D60B8 nonmatching/pal/l10_torval_ruins/func_L10_004D60B8.c --diff
 */
#include "vu0.h"
f32 func_L10_004D60B8(vu0_q origin, vu0_q direction, vu0_q point, f32 length) {
    vu0_q dot[1];
    vu0_q delta = vu0_sub_xyz(point, origin);
    vu0_q product = vu0_mul(delta, direction);
    f32 t;
    dot[0] = vu0_sum_scheduled_xyz(product, vu0_ones());
    t = vu0_read_x(dot[0]) / (length * length);
    t = t < 1.0f ? t : 1.0f;
    return t > 0.0f ? t : 0.0f;
}
