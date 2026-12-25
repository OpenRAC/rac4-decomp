/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/core.h"

/* Writes the index and value of the largest of count values. */
void voice_find_peak(f32 *values, s32 count, s32 *index_out, f32 *peak_out) {
    f32 peak = *values++;
    s32 best = 0;
    s32 i;
    f32 value;
    for (i = 1; i < count; i++) {
        value = *values++;
        if (peak < value) {
            peak = value;
            best = i;
        }
    }
    *index_out = best;
    *peak_out = peak;
}
