#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

f32 path_get_length_from_position(s32);
extern s32 level_splines_view[];


/* Returns the length of the spline with the given id, as computed by the spline length routine,
   or -1 when there is no such spline. */
f32 path_get_length_by_id(s32 spline_id) {
    s32 spline;

    if (spline_id != -1) {
        spline = level_splines_view[spline_id];
        if (spline != 0) {
            return path_get_length_from_position(spline);
        }
    }
    return -1.0f;
}
