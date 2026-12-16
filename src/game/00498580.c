/* cflags: @divpad */
#include "common.h"

extern f32 func_00475710(f32 value, f32 lower, f32 upper);
extern f32 func_00453928(f32);

static inline f32 ease(f32 t) {
    return (func_00453928((1.0f - t) * 3.1415927f) + 1.0f) * 0.5f;
}

/* Repeat a rise, hold and fall cycle with cosine easing on each ramp. */
f32 func_00498580(f32 time, f32 start, f32 hold, f32 ramp) {
    f32 period = start + hold + ramp + ramp;
    f32 rise;
    f32 fall;

    time -= (s32)(time / period) * period;
    if (time < start) {
        return 0.0f;
    }
    rise = start + ramp;
    if (time < rise) {
        return ease(func_00475710(time, start, rise));
    }
    fall = rise + hold;
    if (time < fall) {
        return 1.0f;
    }
    return ease(1.0f - func_00475710(time, fall, period));
}
