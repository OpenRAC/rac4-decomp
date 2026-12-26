#include "common.h"
#include "names/game.h"

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);

/* Eases a float toward an integer target, covering 0.2 of the distance per call with a minimum
   step of 0.01. */
f32 ui_value_approach(f32 *value, s32 target)
{
    return math_approach_fraction(value, (f32)target, 0.2f, 0.01f);
}
