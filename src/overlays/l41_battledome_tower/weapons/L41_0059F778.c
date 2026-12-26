#include "common.h"
#include "names/level_41.h"

extern f32 shield_points;

extern s32 D_00223290;

/* Zeroes the float at `shield_points` and the word at D_00223290. */
void func_L41_0059F778(void) {
    shield_points = 0.0f;
    D_00223290 = 0;
}
