/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 9/52 (5 words differ).
 * First differing words at +0x0, +0x4, +0xC, +0x10.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004FF490 nonmatching/pal/shared/func_L01_004FF490.c --diff
 */
#include "vu0.h"
extern vu0_q *D_L01_00222660;
vu0_q func_L01_004FF490(vu0_q *p) {
    vu0_q *m = p + 12;
    vu0_q v = *D_L01_00222660;
    vu0_q x = p[12];
    vu0_q y = m[1];
    return vu0_transform_point(v, x, y, m + 2, p + 1);
}
