#include "common.h"
#include "names/game.h"

extern f32 math_cos(f32 angle);

/* Returns (1 - cos(pi * value)) / 2, an eased weight from 0 to 1. */
f32 math_ease_cosine(f32 value)
{
    return (1.0f - math_cos(value * 3.1415927410125732421875f)) * 0.5f;
}
