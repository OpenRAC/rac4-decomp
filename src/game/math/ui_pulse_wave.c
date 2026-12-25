/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern f32 math_cos(f32);

static inline f32 ease(f32 t) {
    return (math_cos((1.0f - t) * 3.1415927f) + 1.0f) * 0.5f;
}

/* Repeat a rise, hold and fall cycle with cosine easing on each ramp. */
f32 ui_pulse_wave(f32 time, f32 start, f32 hold, f32 ramp) {
    f32 period = start + hold + ramp + ramp;
    f32 rise;
    f32 fall;

    time -= (s32)(time / period) * period;
    if (time < start) {
        return 0.0f;
    }
    rise = start + ramp;
    if (time < rise) {
        return ease(math_unlerp_clamped(time, start, rise));
    }
    fall = rise + hold;
    if (time < fall) {
        return 1.0f;
    }
    return ease(1.0f - math_unlerp_clamped(time, fall, period));
}
