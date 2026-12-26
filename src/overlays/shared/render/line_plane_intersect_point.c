/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Intersect the line with the plane through point. There is no check
 * for a parallel direction. The XYZ operations preserve origin.w. */
void line_plane_intersect_point(vu0_q *out, const vu0_q *origin, const vu0_q *direction, const vu0_q *point, const vu0_q *normal)
{
    vu0_q scratch[1];
    vu0_q base, step, n, ones, delta, numerator, denominator;
    f32 offsetDot, directionDot, t;

    do {
        base = *origin;
        ones = vu0_ones();
        delta = *point;
        n = *normal;
        delta = vu0_sub_xyz(delta, base);
    } while (0);

    numerator = vu0_mul(n, delta);
    step = *direction;
    denominator = vu0_mul(n, step);

    /* Keep the ACC pairs separate. The direction product can run during
     * the first reduction and the scalar transfer during the second. */
    scratch[0] = vu0_reduce_scheduled_xyz(numerator, ones);
    offsetDot = vu0_read_x(scratch[0]);
    scratch[0] = vu0_sum_scheduled_xyz(denominator, ones);
    directionDot = vu0_read_x(scratch[0]);

    t = offsetDot / directionDot;
    *out = vu0_add_xyz(base, vu0_scale_f(step, t));
}
