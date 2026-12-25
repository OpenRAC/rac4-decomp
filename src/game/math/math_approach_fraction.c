#include "common.h"
#include "names/game.h"

extern f32 fabsf(f32 value);

/* Moves *value toward target by fraction of the gap, at least minimum, snapping when close;
   returns the step. */
f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum)
{
    f32 previous = *value;
    f32 delta = target - previous;

    if (fraction >= 1.0f || fabsf(delta) < minimum) {
        *value = target;
    } else {
        delta *= fraction;
        if (fabsf(delta) < minimum) {
            delta = minimum;
            if (!(previous < target)) {
                delta = -delta;
            }
        }
        *value += delta;
    }
    return delta;
}
