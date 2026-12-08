/* Not matched: PAL SCES_532.85.
 * BYTES 27/152 (19 words differ).
 * Instructions are identical; only registers differ (retail: i in $t0 and the swap temp in $a2,
 * ours: i in $a3 and the temp in $t0). Loop index form and declaration order give the same bytes.
 * Reproduce: python3 tools/check_func.py --version pal func_0014F0B8 nonmatching/pal/core/func_0014F0B8.c --diff
 */
#include "common.h"

/* Builds 13 coefficients in out from 12 reflection values, swapping between out and a local buffer. */
void func_0014F0B8(f32 *k, f32 *out) {
    f32 buf[13];
    f32 *cur = out;
    f32 *prev = buf;
    f32 *tmp;
    s32 i;
    s32 j;
    f32 r;

    out[0] = 1.0f;
    for (i = 0; i < 12; i++) {
        tmp = cur;
        cur = prev;
        prev = tmp;
        r = k[i];
        cur[i + 1] = -r;
        for (j = 1; j <= i; j++) {
            cur[j] = prev[j] - r * prev[i + 1 - j];
        }
    }
}
