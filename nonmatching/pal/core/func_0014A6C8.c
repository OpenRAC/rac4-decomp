/* cflags: @divpad */
/* Not matched: PAL SCES_532.85.
 * BYTES 17/384 (7 words differ).
 * Size, control flow and FP code match; only an allocator tie in the update loop is left:
 * retail keeps the read pointer (next + 4) in t1 and the write pointer in v1, ours swaps them,
 * so the loop setup order and three loop words differ.
 * Reproduce: python3 tools/check_func.py --version pal func_0014A6C8 nonmatching/pal/core/func_0014A6C8.c --diff
 */
#include "common.h"

/* Levinson-Durbin recursion: prediction coefficients into lpc, reflection coefficients into refl, final error. */
void func_0014A6C8(f32 *r, s32 order, f32 *lpc, f32 *refl, f32 *err) {
    f32 tmp[20];
    f32 *cur;
    f32 *next;
    f32 *swap;
    f32 e;
    f32 acc;
    f32 k;
    s32 i;
    s32 j;
    s32 m;

    e = r[0];
    if (e == 0.0f) {
        e = 1e-37f;
    }
    cur = lpc;
    next = lpc;
    if (order & 1) {
        cur = tmp;
    } else {
        next = tmp;
    }
    next[0] = 1.0f;
    cur[0] = 1.0f;
    for (i = 0; i < order; i++) {
        acc = 0.0f;
        for (j = 0; j <= i; j++) {
            acc += cur[j] * r[i + 1 - j];
        }
        k = acc / e;
        if (k > 0.9999f) {
            k = 0.9999f;
        }
        if (k < -0.9999f) {
            k = -0.9999f;
        }
        *refl++ = k;
        swap = cur;
        cur = next;
        next = swap;
        cur[i + 1] = -k;
        for (m = 1; m <= i; m++) {
            cur[m] = next[m] - k * next[i + 1 - m];
        }
        e *= 1.0f - k * k;
    }
    *err = e;
}
