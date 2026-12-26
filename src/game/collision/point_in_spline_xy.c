#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

s32 point_in_polygon_xy(void *, void *, s32);

extern s32 *level_splines_short[];

/* Tells whether a point lies inside the flat polygon of a spline's points; returns the fallback
   value when the index is -1 or the spline is missing or empty. */
s32 point_in_spline_xy(u128 point, s32 spline_index, s32 fallback) {
    s32 *temp_v1;
    s32 temp_a2;

    if (spline_index != -1) {
        temp_v1 = level_splines_short[spline_index];
        if (temp_v1 != NULL) {
            temp_a2 = *temp_v1;
            if (temp_a2 != 0) {
                return point_in_polygon_xy((void *)&point, (void *)(temp_v1 + 4), temp_a2);
            }
        }
    }
    return fallback;
}
