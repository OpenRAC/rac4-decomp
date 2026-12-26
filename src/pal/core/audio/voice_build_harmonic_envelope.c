/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"

extern f32 voice_fast_log2(f32);
extern f32 voice_fast_pow2(f32);
extern s32 voice_pick_harmonic_peaks(f32 *table, f32 *mag, f32 *pos, s32 count, f32 *outA, f32 *outB, s32 max, f32 width);

/* Fills out[256] stepwise from the levels and places `voice_pick_harmonic_peaks` returns, then decays the tail by 0.999. */
void voice_build_harmonic_envelope(f32 *table, f32 *mag, f32 *pos, s32 count, f32 *out, s32 max, f32 width)
{
    f32 levels[100];
    f32 places[256];
    s32 n;
    s32 i;
    s32 k;
    s32 start;
    s32 end;
    f32 value;
    f32 prev;
    f32 place;

    n = voice_pick_harmonic_peaks(table, mag, pos, count, levels, places, max, width);
    k = 0;
    end = 0;
    value = voice_fast_pow2(voice_fast_log2(levels[0]) + -0.05f);
    prev = 0.0f;
    for (i = 0; i < n; i++) {
        start = end;
        place = places[i];
        end = (s32)((prev + place) * 0.5f + 0.5f);
        for (k = start; k < end; k++) {
            out[k] = value;
        }
        value = levels[i];
        prev = place;
    }
    end += (s32)width;
    if (end > 256) {
        end = 256;
    }
    for (i = k; i < end; i++) {
        out[i] = value;
    }
    for (i = end; i < 256; i++) {
        out[i] = out[i - 1] * 0.999f;
    }
}
