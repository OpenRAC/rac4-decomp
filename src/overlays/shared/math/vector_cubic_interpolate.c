/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* The point at t on the cubic through *p1 and *p2, with *p0 before and *p3 behind them. */
void vector_cubic_interpolate(vu0_q *out, vu0_q *p1, vu0_q *p2, vu0_q *p0, vu0_q *p3, f32 t) {
    vu0_q start = vu0_sub_xyz(*p0, *p1);
    vu0_q cube = vu0_sub_xyz(vu0_sub_xyz(*p3, *p2), start);
    vu0_q square = vu0_sub_xyz(start, cube);
    vu0_q line = vu0_sub_xyz(*p2, *p0);
    f32 t2 = t * t;
    f32 t3 = t2 * t;

    *out = vu0_add_xyz(vu0_add_xyz(vu0_add_xyz(vu0_scale_xyz(cube, vu0_float_x(t3)), vu0_scale_xyz(square, vu0_float_x(t2))), vu0_scale_xyz(line, vu0_float_x(t))), *p1);
}
