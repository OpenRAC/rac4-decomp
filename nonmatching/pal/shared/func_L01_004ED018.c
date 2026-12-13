/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 9/52 (5 words differ).
 * First differing words at +0x0, +0x4, +0xC, +0x10.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004ED018 nonmatching/pal/shared/func_L01_004ED018.c --diff
 */
#include "vu0.h"
extern vu0_q *D_L01_00222590;
vu0_q func_L01_004ED018(vu0_q *obj) {
    vu0_q *m = obj + 12;
    vu0_q v = *D_L01_00222590;
    return vu0_transform_point(v, m[0], m[1], m + 2, obj + 1);
}
