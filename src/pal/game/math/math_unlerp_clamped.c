/* cflags: @ee29-01 -O2 -G0 -Wa,-G0 -ffast-math */
#include "common.h"
#include "names/pal/game.h"

static inline f32 smaller(f32 value, f32 upper) {
    return upper < value ? upper : value;
}

static inline f32 larger(f32 value, f32 lower) {
    return lower > value ? lower : value;
}

static inline f32 clamp(f32 value, f32 lower, f32 upper) {
    return larger(smaller(value, upper), lower);
}

/* Returns where value lies from lower to upper as a fraction, clamped to 0 to 1. */
f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper) {
    f32 offset = value - lower;
    f32 span = upper - lower;

    return clamp(offset / span, 0.0f, 1.0f);
}
