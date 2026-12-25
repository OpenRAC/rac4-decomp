/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Writes to out the point of the line from a to b, kept between a and b, where the line through c square to it meets it, and returns how far along that is.
 * The z of the square direction is read before it is set, as on the disc. */
f32 segment_closest_point_xy(vu0_q *out, vu0_q a, vu0_q b, vu0_q c) {
    vu0_q side;
    vu0_q d;
    vu0_q end;
    vu0_q g;
    vu0_q e;
    f32 det;
    f32 t;

    d = vu0_sub_xyz(b, a);
    side = vu0_set_xy(side, vu0_join(vu0_quad_floats(vec_y(d), -vec_x(d)), vu0_pair_const(0, 0)));
    end = vu0_add_xyz(c, side);
    e = vu0_sub_xyz(a, c);
    g = vu0_sub_xyz(c, end);
    det = vec_y(d) * vec_x(g) - vec_x(d) * vec_y(g);
    if (__builtin_fabsf(det) < 0.0001f) {
        *out = a;
        return 0.0f;
    }
    det = 1.0f / det;
    t = (vec_y(g) * vec_x(e) - vec_x(g) * vec_y(e)) * det;
    d = vu0_scale_xyz(d, vu0_float_x(fmin_asm(fmax_asm(t, 0.0f), 1.0f)));
    *out = d;
    *out = vu0_add_xyz(d, a);
    return t;
}
