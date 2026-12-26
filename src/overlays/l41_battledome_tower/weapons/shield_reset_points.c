#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern f32 shield_points;

extern s32 D_00223290;

/* Zeroes the float at `shield_points` and the word at D_00223290. */
void shield_reset_points(void) {
    shield_points = 0.0f;
    D_00223290 = 0;
}
