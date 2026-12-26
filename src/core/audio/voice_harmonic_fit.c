/* cflags: -fno-opt-stack @divpad */
/* C adapted from OpenRAC/rac3-decomp func_00189BD0. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern const f32 voice_harmonic_window[];

/* Compares a spectrum with windowed harmonics of period and returns 1 minus the mean normalized
   residual. */
f32 voice_harmonic_fit(f32 *real, f32 *imag, s32 count, f32 period) {

    const f32 *window = voice_harmonic_window + 112;
    f32 spacing = 512.0f / period;
    s32 step = (s32)(spacing * 32768.0f + 0.5f);
    s32 harmonics = (s32)(count / spacing);
    f32 sum = 0.0f;
    s32 center = 0;
    s32 edge = step >> 1;
    s32 stop = (edge + 0x4000) >> 15;
    s32 i;

    for (i = 1; i <= harmonics; i++) {
        s32 bin;
        s32 start;
        s32 left;
        s32 offset;
        f32 x;
        f32 y;
        f32 re;
        f32 im;
        f32 energy;
        f32 error;
        f32 dx;
        f32 dy;
        f32 *r;
        f32 *p;

        left = stop;
        center += step;
        bin = (center + 0x4000) >> 15;
        r = real + bin;
        p = imag + bin;
        re = *r;
        im = *p;
        offset = (left << 5) - ((center + 0x200) >> 10);
        stop = (center + edge + 0x4000) >> 15;

        energy = 1.0e-16f;
        start = left;
        r = real + start;
        p = imag + start;

        while (offset < -111) {
            x = *r++;
            y = *p++;
            energy += x * x + y * y;
            offset += 32;
            start++;
        }

        error = energy;
        while (offset < 112 && start < stop) {
            f32 w = window[offset];
            x = *r++;
            y = *p++;
            dx = x - re * w;
            dy = y - im * w;
            energy += x * x + y * y;
            error += dx * dx + dy * dy;
            offset += 32;
            start++;
        }

        while (start < stop) {
            start++;
            x = *r++;
            y = *p++;
            dx = x * x + y * y;
            energy += dx;
            error += dx;
        }
        sum += error / energy;
    }
    return 1.0f - sum / harmonics;
}
