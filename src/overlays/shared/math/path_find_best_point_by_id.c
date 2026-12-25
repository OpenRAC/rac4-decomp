#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

f32 path_find_best_segment(s32, s32, s32, s32);
extern s32 level_splines_view[];


/* Looks up the spline with the given id and returns the best segment score of the search along
   it, or -1 when the id is -1 or the slot is empty. */
f32 path_find_best_point_by_id(s32 unused0, s32 unused1, s32 unused2, s32 spline_id) {
    s32 spline;

    if (spline_id != -1) {
        spline = level_splines_view[spline_id];
        if (spline != 0) {
            return path_find_best_segment(unused0, unused1, unused2, spline);
        }
    }
    return -1.0f;
}
