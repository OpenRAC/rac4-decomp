/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* How often an axis fits into a vector. */
static __inline__ f32 share(vu0_q v, vu0_q axis) {
    vu0_q sum[1];
    s32 acc;
    f32 along;

    sum[0] = vu0_sum_acc(vu0_mul(axis, v), vu0_ones(), acc);
    along = vu0_read_x(sum[0]);
    sum[0] = vu0_sum_acc(vu0_mul(axis, axis), vu0_ones(), acc);
    return along / vu0_read_x(sum[0]);
}

/* Splits a vector into the part along an axis and the rest. */
void vector_split_along_axis(const vu0_q *v, const vu0_q *axis, vu0_q *along, vu0_q *across) {
    if (length_of(*axis) <= 0.0f) {
        *along = *v;
        *across = 0;
    } else {
        vu0_q part = vu0_scale_xyz(*axis, vu0_float_x(share(*v, *axis)));

        *along = part;
        *across = vu0_sub_xyz(*v, part);
    }
}
