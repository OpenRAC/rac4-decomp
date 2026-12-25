/* cflags: -fno-opt-stack @divpad */
/* C adapted from OpenRAC/rac3-decomp func_00189198. */
#include "common.h"
#include "names/core.h"

extern void voice_period_candidates(const u8 **, s32 *);
extern void voice_search_cosine_peak(f32 *, f32, f32, f32, s32, const f32 *, f32, const s32 *, f32 *);

/* Searches near period twice for the best cosine-weighted match of the peak distances; writes
   the total weight, refined period and confidence, and returns 0. */
s32 voice_refine_pitch(f32 period, f32 *weights, f32 *distances, s32 count, f32 *total, f32 *refined, f32 *confidence) {
    s32 indices[100];
    const u8 *raw;
    s32 length;
    f32 maximum;
    f32 peak;
    s32 i;
    s32 j;
    u32 nearest;
    f32 sum;
    f32 delta;
    f32 error;
    f32 low;
    f32 high;
    f32 step;
    f32 scale = 2048.0f;

    for (i = 0; i < count; i++) {
        indices[i] = (s32)(distances[i] * scale + 0.001f + 0.5f);
    }

    voice_period_candidates(&raw, &length);
    peak = period;
    nearest = 0;
    error = period - ((const f32 *)raw)[0];
    error *= error;
    for (j = 1; j < length; j++) {
        delta = peak - ((const f32 *)raw)[j];
        if (delta * delta < error) {
            error = delta * delta;
            nearest = j;
        }
    }
    if (nearest) {
        period = ((const f32 *)raw)[nearest] - ((const f32 *)raw)[nearest - 1];
        if (nearest < (u32)(length - 1)) {
            period = (((const f32 *)raw)[nearest + 1] - ((const f32 *)raw)[nearest - 1]) * 0.5f;
        }
    } else {
        period = ((const f32 *)raw)[1] - ((const f32 *)raw)[0];
    }
    sum = 1.0e-10f;
    for (i = 0; i < count; i++) {
        sum += weights[i];
    }

    maximum = 0.0f;
    step = period * 0.375f;
    low = peak - period * 0.75f;
    if (low < 8.0f) {
        low = 8.0f;
    }
    high = peak + period * 0.75f;
    if (high > 160.0f) {
        high = 160.0f;
    }
    voice_search_cosine_peak(&maximum, step, low, high, count, weights, sum, indices, &peak);

    step = period * 0.125f;
    low = peak - period * 0.25f;
    if (low < 8.0f) {
        low = 8.0f;
    }
    high = peak + period * 0.25f;
    if (high > 160.0f) {
        high = 160.0f;
    }
    voice_search_cosine_peak(&maximum, step, low, high, count, weights, sum, indices, &peak);

    *total = sum;
    maximum *= 0.5f;
    *confidence = maximum / sum;
    *refined = peak;
    return 0;
}
