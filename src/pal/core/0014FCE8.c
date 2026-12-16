#include "common.h"

static inline f32 lerp_at(f32 *p, s32 idx, f32 t)
{
    return p[idx] + t * (p[idx + 1] - p[idx]);
}

/* Resamples two channels at a quadratic pitch curve, blending each with its history buffer in state, then adds offset to out[start..count). */
void func_0014FCE8__pal(s32 count, s32 start, f32 *state, f32 *out, f32 *srcL, f32 *outR, f32 *srcR, f32 offset, f32 step, f32 unused, f32 mix)
{
    f32 *histL = state + 0x202;
    f32 *histR = state + 0x243;
    f32 pos;
    s32 i;

    histL[0x40] = histL[0x3F];
    histR[0x40] = histR[0x3F];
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
        l = lerp_at(srcL, idx, x);
        r = lerp_at(histL, idx, x);
        out[i] = l + mix * (r - l);
        l = lerp_at(srcR, idx, x);
        r = lerp_at(histR, idx, x);
        *outR++ = l + mix * (r - l);
    }
    for (i = start; i < count; i++) {
        out[i] += offset;
    }
}
