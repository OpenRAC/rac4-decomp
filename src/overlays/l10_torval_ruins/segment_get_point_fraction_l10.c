/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Dot product of the xyz of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    union { vu0_q q; f32 x; } sum;
    vu0_q products = vu0_mul(a, b);
    s32 acc;

    sum.q = vu0_sum_acc(products, vu0_ones(), acc);
    return vu0_read_x(sum.q);
}

/* Tells how far along a line from a start place a point lies, as a share of its length from 0 to 1. */
f32 segment_get_point_fraction_l10(vu0_q from, vu0_q segment, vu0_q point, f32 length) {
    f32 fraction = dot(vu0_sub_xyz(point, from), segment) / (length * length);

    fraction = fraction > 1.0f ? 1.0f : fraction;
    return fraction < 0.0f ? 0.0f : fraction;
}
