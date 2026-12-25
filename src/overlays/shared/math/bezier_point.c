/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* The point of a cubic Bezier curve at a time from 0 to 1. */
vu0_q bezier_point(vu0_q a, vu0_q b, vu0_q c, vu0_q d, f32 t) {
    f32 rest = 1.0f - t;
    vu0_q sum;

    sum = vu0_add_xyz(vu0_scale_xyz(a, vu0_float_x(rest * rest * rest)), vu0_scale_xyz(b, vu0_float_x(t * 3.0f * rest * rest)));
    sum = vu0_add_xyz(sum, vu0_scale_xyz(c, vu0_float_x(t * 3.0f * t * rest)));
    return vu0_add_xyz(sum, vu0_scale_xyz(d, vu0_float_x(t * t * t)));
}
