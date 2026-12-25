#include "common.h"
#include "names/core.h"

/* Match the separate half-value lifetimes observed in the two retail arms. */
extern f32 func_001364F0(f32);
static inline f32 clamp_low(f32 x) { return x > 8.0f ? x : 8.0f; }
static inline f32 clamp_high(f32 x) { return x > 160.0f ? 160.0f : x; }
static inline f32 round_offset(f32 x) {
    f32 offset;
    if (x > 0.0f) {
        offset = 0.5f;
        offset = x + offset;
    } else {
        offset = 0.5f;
        offset = x - offset;
    }
    return offset;
}
/* Clamps a period to 8..160 samples and returns its logarithmic code. */
s32 voice_quantize_period(f32 period) {
    period = clamp_low(period);
    period = clamp_high(period);
    return (s32)round_offset((5.075174f - func_001364F0(period)) * 85.12109f);
}
