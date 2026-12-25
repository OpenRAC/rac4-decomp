/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern f32 seconds_per_frame;

static __inline__ vu0_q keep(vu0_q sum, vu0_q *saved) {
    saved[0] = sum;
    return sum;
}

static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(keep(vu0_sum_slot_xyz(vu0_mul(v, v), vu0_ones(), saved), saved));
}

/* Finds the velocity and the acceleration at the middle one of three timed points; both are zero where the points or their times fall together. */
void motion_fit_mid_derivatives(vu0_q *velocity, vu0_q *acceleration, const vu0_q *before, const vu0_q *at, const vu0_q *after, const s32 *time_before, const s32 *time_at, const s32 *time_after) {
    f32 second = seconds_per_frame * 1000.0f;
    f32 next = (f32)(*time_after - *time_at) / second;
    f32 last = (f32)(*time_at - *time_before) / second;
    f32 both = last + next;

    if (next == 0.0f || distance2(*at, *after) < 0.02f) {
        qzero_r(velocity);
        qzero_r(acceleration);
    } else if (last == 0.0f || distance2(*before, *at) < 0.02f) {
        *velocity = vu0_sub_xyz(*after, *at);
        *velocity = vu0_scale_xyz(*velocity, vu0_float_x(1.0f / next));
        qzero_r(acceleration);
    } else {
        f32 a = last * both;
        f32 b = both * next;

        f32 pull = next / a;
        f32 rate_last = 1.0f / last;
        f32 rate_next = 1.0f / next;
        f32 push = last / b;
        f32 product = last * next;
        f32 bend_before, bend_at, bend_after;

        *velocity = vu0_add_xyz(vu0_add_xyz(vu0_scale_xyz(vu0_neg_xyz(*before), vu0_float_x(pull)), vu0_scale_xyz(*at, vu0_float_x(rate_last - rate_next))), vu0_scale_xyz(*after, vu0_float_x(push)));
        bend_before = 2.0f / a;
        bend_at = 2.0f / product;
        bend_after = 2.0f / b;
        *acceleration = vu0_add_xyz(vu0_sub_xyz(vu0_scale_xyz(*before, vu0_float_x(bend_before)), vu0_scale_xyz(*at, vu0_float_x(bend_at))), vu0_scale_xyz(*after, vu0_float_x(bend_after)));
    }
}
