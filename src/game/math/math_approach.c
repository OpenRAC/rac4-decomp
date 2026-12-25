/* cflags: -ffast-math -fno-delayed-branch */
#include "common.h"
#include "names/game.h"

/* Moves *current toward target by at most step and returns the remaining distance. */
f32 math_approach(f32 *current, f32 target, f32 step)
{
    f32 value = *current;
    f32 negative = -step;
    f32 delta = target - value;
    delta = delta > step ? step : delta;
    delta = delta < negative ? negative : delta;
    value += delta;
    *current = value;
    return __builtin_fabsf(target - value);
}
