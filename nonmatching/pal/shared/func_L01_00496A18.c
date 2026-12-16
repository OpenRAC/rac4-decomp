/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 8/156 (2 words differ).
 * First differing words at +0x44, +0x48.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00496A18 nonmatching/pal/shared/func_L01_00496A18.c --diff
 */
#include "vu0.h"
extern vu0_q func_L01_00496B70(u8 *);
extern f32 D_L01_003AA3B0[][2];
s32 func_L01_00496A18(u8 *self, s32 index) {
    vu0_q tmp[1];
    vu0_q point = func_L01_00496B70(self);
    vu0_q delta = vu0_sub_xyz(*(vu0_q *)(self + 0x10), point);
    f32 dist, lo, hi;
    s32 result = 0;
    tmp[0] = vu0_sum_xy(vu0_mul(delta, delta));
    dist = vec_x(tmp[0]);
    lo = D_L01_003AA3B0[index][0];
    if (lo * lo <= dist) {
        hi = D_L01_003AA3B0[index][1];
        if (dist <= hi * hi)
            result = 1;
    }
    return result;
}
