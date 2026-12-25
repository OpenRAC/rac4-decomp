/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    union { vu0_q q; f32 x; } sum;
    vu0_q products = vu0_mul(a, b);
    s32 acc;

    sum.q = vu0_sum_acc(products, vu0_ones(), acc);
    return vu0_read_x(sum.q);
}

static __inline__ void give(vu0_q *place, const vu0_q *by) {
    *place = vu0_add_xyz(*place, *by);
}

static __inline__ vu0_q between(vu0_q a, vu0_q b) {
    return vu0_sub_xyz(b, a);
}

/* Keeps two linked places the rest length apart: moves each one that is free by half of the error. */
void chain_link_constrain(vu0_q *a, vu0_q *b, s32 move_a, s32 move_b, f32 square) {
    vu0_q apart = between(*a, *b);
    vu0_q step, change;
    f32 share = square / (dot(apart, apart) + square) - 0.5f;

    step = vu0_scale_xyz(apart, vu0_float_x(share));
    change = step;
    if (move_a) {
        *a = vu0_sub_xyz(*a, change);
    }
    if (move_b) {
        change = *b;
        give(&change, &step);
        *b = change;
    }
}
