/* cflags: @divpad */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/core.h"

/* Resamples the 65-bin table by rate and offset from bin start on, then shifts it so that its
   mean is unchanged. */
void voice_shift_spectrum(f32 *spectrum, s16 offset, s16 start, f32 *shifted, f32 rate)
{
    f32 sum_in = 0.0f;
    f32 sum_out = 0.0f;
    f32 shift;
    s32 i;

    if (rate == 1.0f && offset == 0 && start == 0) {
        return;
    }
    for (i = 0; i < 65; i++) {
        if (i >= start) {
            s32 j = (s32)(i * rate) + offset;

            shifted[i] = spectrum[j];
            if (j < 65) {
                shifted[i] = spectrum[j];
            } else {
                shifted[i] = spectrum[64];
            }
        } else {
            shifted[i] = spectrum[i];
        }
        sum_in += spectrum[i];
        sum_out += shifted[i];
    }
    shift = sum_in - sum_out;
    shift = shift / 65.0f;
    for (i = 0; i < 65; i++) {
        spectrum[i] = shifted[i] + shift;
    }
}
