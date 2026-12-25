#include "common.h"
#include "names/core.h"

static inline f32 lerp_at(f32 *p, s32 idx, f32 t)
{
    return p[idx] + t * (p[idx + 1] - p[idx]);
}

/* Resamples two channels along a warped frequency curve, blends each with its saved history by
   mix, and adds offset to the first output from start on. */
void voice_interpolate_harmonics(s32 count, s32 start, f32 *state, f32 *out, f32 *levels, f32 *outR, f32 *phases, f32 offset, f32 step, f32 unused, f32 mix)
{
    f32 *prev_levels = state + 0x202;
    f32 *prev_phases = state + 0x243;
    f32 pos;
    s32 i;

    prev_levels[0x40] = prev_levels[0x3F];
    prev_phases[0x40] = prev_phases[0x3F];
    pos = step;
    for (i = 0; i < count; i++) {
        f32 curve;
        f32 x;
        f32 l;
        f32 r;
        s32 idx;

        if (pos > 97.0f) {
            curve = pos * (pos * -0.0016021728515625f + 1.40234375f) + 1.7890625f;
        } else {
            curve = pos * 1.26953125f;
        }
        x = curve * 0.25f;
        pos += step;
        idx = (s32)x;
        x -= (f32)idx;
        l = lerp_at(levels, idx, x);
        r = lerp_at(prev_levels, idx, x);
        out[i] = l + mix * (r - l);
        l = lerp_at(phases, idx, x);
        r = lerp_at(prev_phases, idx, x);
        *outR++ = l + mix * (r - l);
    }
    for (i = start; i < count; i++) {
        out[i] += offset;
    }
}
