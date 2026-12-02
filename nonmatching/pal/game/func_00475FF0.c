/* cflags: -ffast-math -fno-schedule-insns */
/* Not matching yet. SIZE ours 36 / disc 44.
 * Reproduce with
 * python tools/check_func.py --version pal func_00475FF0 nonmatching/pal/game/func_00475FF0.c --diff
 */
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
    f32 span = upper - lower;
    f32 offset = value - lower;

    return clamp(offset / span, 0.0f, 1.0f);
}
