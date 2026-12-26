/* cflags: -G0 -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern f32 *voice_cosine_table;
extern void voice_find_peak(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3);
extern f32 voice_fast_log2(f32 value);

/* Boosts or cuts bins 1 through 63 of a log spectrum toward a five-point envelope derived from
   the predictor terms in arg1, then shifts it so that the peak level is unchanged. */
void voice_adjust_spectrum(f32 *spectrum, f32 *coeff, f32 gain)
{
    f32 env[5];
    s32 idx;
    f32 peak;
    s32 idx2;
    f32 peak2;
    f32 prod;
    f32 base;
    f32 sq;
    f32 lin;
    f32 delta;
    f32 lo;
    f32 fraction;
    f32 interp;
    s32 i;
    s32 j;
    s32 k;

    voice_find_peak(spectrum, 0x40, &idx, &peak);
    prod = 1.0f;
    for (i = 0; i < 11; i++) {
        prod *= 1.0f - coeff[i + 1] * coeff[i + 1];
    }
    base = gain - voice_fast_log2(prod) * 0.5f;
    sq = coeff[0] * coeff[0] + 1.0f;
    lin = coeff[0] * -2.0f;
    for (i = 0, j = 0; i < 5; j += 32, i++) {
        env[i] = base - voice_fast_log2(sq + lin * voice_cosine_table[j]) * 0.5f;
    }
    for (k = 1; k < 0x40; k++) {
        fraction = (k & 15) * 0.0625f;
        lo = env[k >> 4];
        interp = lo + fraction * (env[(k >> 4) + 1] - lo);
        delta = (spectrum[k] - interp) * 0.5f;
        if (delta > 0.2630344033241272f) {
            delta = 0.2630344033241272f;
        }
        delta = (delta > -1.0f) ? delta : -1.0f;
        if (k < 16) {
            delta *= k * 0.0625f;
        }
        spectrum[k] = spectrum[k] + delta;
    }
    voice_find_peak(spectrum, 0x40, &idx2, &peak2);
    delta = peak - peak2;
    for (k = 0; k < 0x40; k++) {
        spectrum[k] += delta;
    }
}
