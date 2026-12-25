#include "common.h"
#include "names/game.h"

/* Returns a + (b - a) * t. */
f32 lerp_float(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}
