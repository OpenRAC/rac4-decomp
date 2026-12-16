/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 10/236 (9 words differ).
 * First differing words at +0x38, +0x3C, +0x40, +0x4C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L14_0055D030 nonmatching/pal/l14_ghost_station/func_L14_0055D030.c --diff
 */
#include "vu0.h"
extern s16 **D_L14_0021E774;
extern u8 *D_L14_00223210;

s32 func_L14_0055D030(u8 *obj, s32 index) {
    vu0_q buf[2], v, w;
    s16 *p;
    u8 *item;
    s32 best = -1;
    f32 dist, min;
    if (index == -1)
        goto done;
    min = 9999.f;
    p = D_L14_0021E774[index];
    while (p && (p[-1] >= 0 || p == D_L14_0021E774[index])) {
        item = D_L14_00223210 + (*p & 0x7fff) * 64;
        if (!item)
            break;
        w = vu0_ones();
        v = vu0_sub_xyz(*(vu0_q *)(item + 0x30), *(vu0_q *)(obj + 0x10));
        buf[1] = vu0_sqrt_x(buf, vu0_sum_scheduled_xyz(vu0_square(v), w));
        dist = vu0_read_x(buf[1]);
        if (dist < min) {
            min = dist;
            best = *p & 0x7fff;
        }
        p++;
    }
done:
    return best;
}
