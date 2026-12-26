/* cflags: -ffast-math -fno-delayed-branch */
#include "common.h"
#include "names/levels.h"

// Move the stored value toward the target by at most the limit and return the distance left.
f32 float_move_toward(f32 *state, f32 value, f32 limit) {
    f32 current = *state;
    f32 low = -limit;
    f32 difference = value - current;
    difference = difference > limit ? limit : difference;
    difference = difference < low ? low : difference;
    current = current + difference;
    *state = current;
    value = value - current;
    return __builtin_fabsf(value);
}
