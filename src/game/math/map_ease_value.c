#include "common.h"
#include "names/game.h"

extern f32 math_approach_fraction(f32 *, f32, f32, f32);

/* Eases a value 20 percent of the way toward a target with a minimum step of 0.03. */
f32 map_ease_value(f32 *value, f32 target)
{
    return math_approach_fraction(value, target, 0.2f, 0.03f);
}
