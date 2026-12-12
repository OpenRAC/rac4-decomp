#include "common.h"
#include "vu0.h"

/* Step the current value toward the target and return the remaining distance. */
f32 func_L01_00598DF8(s32 *current, s32 target, s32 step)
{
    s32 value = *current;
    s32 minimum = -step;
    s32 delta = target - value;
    s32 remaining;

    if (delta > step) {
        delta = step;
    }
    if (delta < minimum) {
        delta = minimum;
    }

    value += delta;
    remaining = target - value;
    *current = value;
    return (f32)abs_asm(remaining);
}
