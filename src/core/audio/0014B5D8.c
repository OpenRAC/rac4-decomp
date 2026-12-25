/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/core.h"

extern f32 D_001A1958[];
extern f32 func_00148648(const f32 *, const f32 *, s32);
extern f32 voice_parabolic_peak(f32 *, f32, f32, f32);
extern f32 sqrtf(f32);

/* Find the strongest correlation near the pitch and normalize its amplitude. */
f32 func_0014B5D8(f32 *samples, s32 length, f32 *out, f32 pitch, f32 range)
{
    f32 values[3];
    f32 best = D_001A1958[0];
    f32 score;
    f32 result;
    f32 left;
    f32 right;
    s32 radius;
    s32 first, last, i;
    s32 pos = 0;
    s32 peak = 0;
    s32 lag;

    range *= pitch;
    radius = (s32)(range + 0.5f);
    values[0] = values[1] = values[2] = 0.0f;
    if (radius > 4)
        radius = 4;
    range = pitch - radius;
    first = (s32)(range + 0.5f);
    range = pitch + radius;
    last = (s32)(range + 0.5f);
    if (first < 8)
        first = 8;
    if (last > 160)
        last = 160;
    i = first;
    do {
        score = func_00148648(samples, samples + i, length - i);
        if (score > best) {
            best = score;
            peak = pos;
            values[0] = values[1];
        } else if (peak == pos - 1) {
            values[2] = score;
        }
        values[1] = score;
        pos++;
        i++;
    } while (i <= last);
    lag = peak + first;
    if (first < lag && lag < last)
        result = lag + voice_parabolic_peak(out, values[0], best, values[2]);
    else {
        result = (f32)lag;
        *out = best;
    }
    left = func_00148648(samples, samples, length - lag);
    right = func_00148648(samples + lag, samples + lag, length - lag);
    *out /= sqrtf(left * right + 1.0e-6f);
    return result;
}
