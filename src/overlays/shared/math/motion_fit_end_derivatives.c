/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern f32 seconds_per_frame;

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q way = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(way, way), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Fits a parabola through three timed points and writes the velocity and acceleration at the last one,
 * with special cases for a still or missing step. */
void motion_fit_end_derivatives(vu0_q *velocity, vu0_q *acceleration, vu0_q *p0, vu0_q *p1, vu0_q *p2, s32 *t0, s32 *t1, s32 *t2) {
    f32 rate = seconds_per_frame * 1000.0f;
    f32 step = (f32)(*t2 - *t1) / rate;
    f32 before = (f32)(*t1 - *t0) / rate;
    f32 sum, a, b, c, d, e, f;
    vu0_q from, to;

    if (step == 0.0f || (from = *p1, to = *p2, distance2(from, to) < 0.02f)) {
        qzero_r(velocity);
        qzero_r(acceleration);
    } else if (before == 0.0f || distance2(*p0, *p1) < 0.02f) {
        *velocity = vu0_sub_xyz(to, from);
        *velocity = vu0_scale_xyz(*velocity, vu0_float_x(1.0f / step));
        qzero_r(acceleration);
    } else {
        sum = before + step;
        a = step / (before * sum);
        b = 1.0f / before;
        b += 1.0f / step;
        c = 1.0f / step + 1.0f / sum;
        d = 2.0f / (before * sum);
        e = 2.0f / (before * step);
        f = 2.0f / (step * sum);
        *velocity = vu0_add_xyz(vu0_sub_xyz(vu0_scale_xyz(*p0, vu0_float_x(a)), vu0_scale_xyz(*p1, vu0_float_x(b))),
                                vu0_scale_xyz(*p2, vu0_float_x(c)));
        *acceleration = vu0_add_xyz(vu0_sub_xyz(vu0_scale_xyz(*p0, vu0_float_x(d)), vu0_scale_xyz(*p1, vu0_float_x(e))),
                                    vu0_scale_xyz(*p2, vu0_float_x(f)));
    }
}
