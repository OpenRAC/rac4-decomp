/* cflags: @ee29-01 -O2 -G0 -Wa,-G0 -ffast-math */
#include "common.h"

static inline f32 smaller(f32 value, f32 upper) {
    return upper < value ? upper : value;
}

static inline f32 larger(f32 value, f32 lower) {
    return lower > value ? lower : value;
}

static inline f32 clamp(f32 value, f32 lower, f32 upper) {
    return larger(smaller(value, upper), lower);
}

f32 func_00475FF0(f32 value, f32 lower, f32 upper) {
    f32 offset = value - lower;
    f32 span = upper - lower;

    return clamp(offset / span, 0.0f, 1.0f);
}
