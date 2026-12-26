/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern f32 voice_fast_pow2(f32);

/* Adds a growing ramp to a[] plus a bias on even entries (the bias grows once i reaches scale * 0.1875), and maps b[] through `voice_fast_pow2`. */
void voice_prepare_harmonic_phases(s32 n, f32 *a, f32 *b, f32 step, f32 scale) {
    s32 i;
    s32 limit;
    f32 ramp;
    f32 bias;

    limit = (s32)(scale * 0.1875f);
    ramp = step;
    bias = 0.31830987f;
    for (i = 0; i < n; i++) {
        a[i] = a[i] + ramp;
        ramp += step;
        if (i >= limit) {
            bias += 0.015915494f;
        }
        if (!(i & 1)) {
            a[i] = a[i] + bias;
        }
        b[i] = voice_fast_pow2(b[i]);
    }
}
