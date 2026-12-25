/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"

void voice_complex_energy(f32 *arg0, f32 *arg1, s32 arg2, f32 *arg3);
void voice_find_local_peaks(const f32 *values, s32 first, s32 end, s32 capacity, s32 *positions, s32 *count_out);
f32 voice_parabolic_peak(f32 *arg0, f32 fparg0, f32 fparg1, f32 fparg2);

/* Finds peaks in the 256-bin energy of a spectrum and refines each position and level by
   parabola; with fewer than four peaks samples every seventh bin, 36 in all. */
void voice_measure_peaks(f32 *real, f32 *imag, f32 *energy, f32 *levels, f32 *positions, s32 *count, s32 capacity)
{
    s32 peaks[100];
    s32 i;
    s32 p;
    f32 x;
    f32 step;
    f32 *dst;
    f32 *pos;
    u32 sample;

    voice_complex_energy(real, imag, 256, energy);
    voice_find_local_peaks(energy, 0, 256, capacity, peaks, count);
    for (i = 0; i < *count; i++) {
        p = peaks[i];
        positions[i] = (f32)p + voice_parabolic_peak(&levels[i], energy[p - 1], energy[p], energy[p + 1]);
    }
    if (*count < 4) {
        step = 7.0f;
        x = step;
        dst = levels;
        pos = positions;
        sample = (u32)(energy + 7);
        for (p = 0; p < 36; p++) {
            *pos = x;
            x += step;
            ++pos;
            *dst++ = *(f32 *)sample;
            sample += 7 * sizeof(*energy);
        }
        *count = 36;
    }
}
