/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern s32 voice_vu_mode[];
extern void voice_find_peak(f32 *, s32, s32 *, f32 *);
extern void voice_scale_vector(f32 *, s32, f32, f32 *);
extern void voice_scale_fourth_root(f32 *, s32, f32, f32 *);
extern void voice_peak_distances(f32 *, f32 *, s32, f32 *, f32 *, s32 *, s32, f32);
extern s32 voice_refine_pitch(f32, f32 *, f32 *, s32, f32 *, f32 *, f32 *);
extern f32 voice_map_pitch_strength(f32, f32, f32);

/* Normalize spectral peaks and refine the pitch estimate. */
void voice_refine_pitch_from_peaks(s32 *state, f32 *spec, f32 *pitch, f32 *level, f32 *values, f32 *bins, s32 length, s32 capacity)
{
    f32 normalized[256];
    f32 samples[100];
    f32 input[100];
    s32 index;
    f32 peak;
    f32 tmp;
    s32 count;
    f32 total;
    f32 frequency;
    f32 score;
    f32 initial = *pitch;
    f32 scaled = initial * 0.16796875f;
    f32 step = 512.0f / initial;
    s32 n = scaled >= 0.0f ? (s32)scaled : (s32)(scaled - 1.0f);
    f32 limit;
    s32 width;
    f32 scale;
    f32 result;
    s32 i;

    if (n < 5)
        n = 5;
    limit = (n + 0.125f) * step;
    if (limit > 160.0f)
        limit = 160.0f;
    width = (s32)(limit + 0.5f);
    width++;
    for (index = 0; index < length; index++) {
        if (bins[index] > limit)
            break;
    }
    n = index;
    if (n > 0) {
        voice_find_peak(values, n, &index, &peak);
        voice_find_peak(spec, width, &index, &tmp);
        peak = tmp < peak ? peak : tmp;
        if (peak == 0.0f)
            scale = 1.0f;
        else
            scale = 1.0f / peak;
        if (voice_vu_mode[0] > 0)
            voice_scale_vector(values, n, scale, values);
        else
            voice_scale_fourth_root(values, n, scale, values);
        if (voice_vu_mode[0] > 0)
            voice_scale_vector(spec, width, scale, normalized);
        else
            voice_scale_fourth_root(spec, width, scale, normalized);
        for (i = 0; i < n; i++) {
            f32 sample;
            tmp = bins[i];
            sample = normalized[(s32)(tmp + 0.5f)];
            if (values[i] < sample) {
                tmp = values[i] / sample;
                tmp *= tmp;
                values[i] *= tmp * tmp;
            }
        }
        voice_peak_distances(values, bins, n, samples, input, &count, capacity, 54.4f);
        voice_refine_pitch(initial, samples, input, count, &total, &frequency, &score);
    } else {
        frequency = initial;
        score = 0.0f;
    }
    result = voice_map_pitch_strength(*(f32 *)state * -0.5f + 4.5f, 13.0f, score);
    *(f32 *)state = result;
    *pitch = frequency;
    *level = result;
}
