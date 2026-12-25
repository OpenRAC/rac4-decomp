/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

/* Blends two strengths by a ratio chosen from their difference and the score `score`, clamped to
   0..1, and saves the level used. */
f32 voice_interpolate_strength(f32 previous, f32 current, f32 level, f32 *saved_level, f32 score) {
    f32 var_f0;
    f32 var_f14;
    f32 var_f1;

    var_f14 = level;
    if (*saved_level < 0.1f) {
        *saved_level = 0.1f;
    }
    if (var_f14 < 0.1f) {
        var_f14 = 0.1f;
    }
    if (fabsf(current - previous) < 0.15f) {
        var_f0 = (current + previous) * 0.5f;
        goto clamp;
    }
    if (score < 0.35f) {
        if (previous < current) {
            goto block_15;
        }
        goto block_14;
    }
    if (!(previous < current)) {
        goto block_15;
    }
block_14:
    var_f0 = (current * score) / var_f14;
    goto clamp;
block_15:
    var_f1 = previous * score;
    var_f0 = var_f1 / *saved_level;
clamp:
    if (var_f0 < 0.0f) {
        var_f0 = 0.0f;
    }
    if (var_f0 > 1.0f) {
        var_f0 = 1.0f;
    }
    *saved_level = var_f14;
    return var_f0;
}
