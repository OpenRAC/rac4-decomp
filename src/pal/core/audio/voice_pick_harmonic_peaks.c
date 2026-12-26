#include "common.h"
#include "names/pal/core.h"

/* Picks the largest mag[] in each width-wide pos[] window up to 256 (else table[] at the window centre plus 1e-6f) and returns the count. */
s32 voice_pick_harmonic_peaks(f32 *table, f32 *mag, f32 *pos, s32 count, f32 *outA, f32 *outB, s32 max, f32 width)
{
    f32 half = width * 0.5f;
    f32 lo = half;
    f32 hi = half + width;
    s32 n = 0;
    s32 j = 0;
    s32 k;
    f32 best;

    while (pos[j] < lo && j < count) {
        j++;
    }
    while (lo < 256.0f - half && n < max) {
        best = 0.0f;
        if (j < count) {
            k = j;
            if (pos[k] < hi) {
                do {
                    if (best < mag[k]) {
                        best = mag[k];
                        j = k;
                    }
                    k++;
                } while (pos[k] < hi && k < count);
            }
        }
        if (0.0f < best) {
            outA[n] = best;
            outB[n] = pos[j];
        } else {
            k = (s32)((lo + hi) * 0.5f + 0.5f);
            outA[n] = table[k] + 1e-6f;
            outB[n] = (f32)k;
        }
        lo = outB[n] + half;
        hi = lo + width;
        if (256.0f < hi) {
            hi = 256.0f;
        }
        n++;
        while (pos[j] < lo && j < count) {
            j++;
        }
    }
    return n;
}
