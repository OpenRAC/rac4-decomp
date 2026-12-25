/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

/* Use Levinson-Durbin recursion to compute prediction and reflection coefficients and the residual error. */
void voice_levinson_durbin(f32 *corr, s32 order, f32 *coeff, f32 *reflection, f32 *err)
{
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
    s32 back;

    e = corr[0];
    if (e == 0.0f) {
        e = 1e-37f;
    }
    cur = coeff;
    next = coeff;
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
            acc += cur[j] * corr[i + 1 - j];
        }
        k = acc / e;
        if (k > 0.9999f) {
            k = 0.9999f;
        }
        if (k < -0.9999f) {
            k = -0.9999f;
        }
        *reflection++ = k;
        swap = cur;
        cur = next;
        next = swap;
        cur[i + 1] = -k;
        for (back = i, m = 1; m <= i; m++, back--) {
            cur[m] = next[m] - k * next[back];
        }
        e *= 1.0f - k * k;
    }
    *err = e;
}
