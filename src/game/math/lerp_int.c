#include "common.h"
#include "names/game.h"

/* Computes from + (s32)((to - from) * t): a linear blend between two ints scaled by a float factor. */
s32 lerp_int(s32 from, s32 to, f32 t) {
    return from + (s32)((to - from) * t);
}
