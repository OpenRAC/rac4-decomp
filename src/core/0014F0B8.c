/* cflags: -G64 -fno-opt-stack */
/* C adapted from OpenRAC/rac3-decomp PAL's func_0018BE50. */
#include "common.h"

void func_0014F0B8(f32 *reflection, f32 *coeff) {
    f32 scratch[13];
    f32 *other = scratch;
    f32 *previous;
    s32 i;
    s32 j;

    coeff[0] = 1.0f;
    for (i = 0; i < 12; i++) {
        f32 k = reflection[i];
        s32 m;

        previous = coeff;
        coeff = other;
        other = previous;
        coeff[i + 1] = -k;
        for (j = 1, m = i; j <= i; j++, m--) {
            coeff[j] = other[j] - k * other[m];
        }
    }
}
