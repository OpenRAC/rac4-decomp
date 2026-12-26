#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

s32 segment_intersect_2d(u128 arg0, u128 arg1, u128 arg2, u128 arg3, f32 *out);

extern u128 *level_splines[];

/* Returns the fraction along the segment from one point to another where it first crosses a side
   of the spline taken as a polygon outline, or -1. The closing side counts only when closed is
   nonzero. */
f32 spline_segment_crossing_fraction(u128 from, u128 to, s32 spline_index, s64 closed) {
    f32 result;
    u128 *spline;
    s32 i;

    spline = level_splines[spline_index];
    for (i = 1; i < *(s32 *)spline; i++) {
        if (segment_intersect_2d(from, to, spline[i], spline[i + 1], &result)) {
            return result;
        }
    }
    if (closed != 0) {
        if (segment_intersect_2d(from, to, spline[*(s32 *)spline], spline[1], &result)) {
            return result;
        }
    }
    return -1.0f;
}
