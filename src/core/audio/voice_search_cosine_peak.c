/* cflags: -O2 -G8 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern f32 *voice_cosine_table[];

/* Steps x from x to end and scores each period by init plus the cosines of x times each harmonic
   position, weighted; keeps the best score and x. */
void voice_search_cosine_peak(f32 *score, f32 step, f32 period, f32 limit, s32 count, const f32 *weights, f32 offset, const s32 *positions, f32 *best_period)
{
    f32 kk = 4096.0f;

    while (period <= limit) {
        f32 total = offset;
        f32 cur = *score;
        s32 xi = (s32)(period * kk + 0.5f);
        f32 nx = period + step;
        s32 i;

        for (i = 0; i < count; i++) {
            total += weights[i] * voice_cosine_table[0][(u32)(xi * positions[i] + 0x800000) >> 24];
        }
        if (cur < total) {
            *score = total;
            *best_period = period;
        }
        period = nx;
    }
}
