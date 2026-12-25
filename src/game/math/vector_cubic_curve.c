/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Gives the point at t of a cubic curve through two ends with two handles; w is zero. */
vu0_q vector_cubic_curve(vu0_q start, vu0_q end, vu0_q from, vu0_q to, f32 t) {
    vu0_q cubic;
    vu0_q square;
    vu0_q linear;

    if (t == 0.0f) {
        return start;
    }
    if (t == 1.0f) {
        return end;
    }
    square = vu0_sub_xyz(to, end);
    linear = vu0_sub_xyz(end, from);
    cubic = vu0_copy(square);
    square = vu0_sub_xyz(square, vu0_sub_xyz(from, start));
    square = vu0_scale_xyz(square, vu0_float_x(t * t));
    cubic = vu0_scale_xyz(cubic, vu0_float_x(t * t * t));
    cubic = vu0_add_xyz(cubic, square);
    linear = vu0_scale_xyz(linear, vu0_float_x(t));
    cubic = vu0_add_xyz(cubic, linear);
    cubic = vu0_add_xyz(cubic, start);
    return vu0_set_w(cubic, vu0_w_bits(0));
}
