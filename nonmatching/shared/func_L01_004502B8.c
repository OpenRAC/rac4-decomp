/* Not matching yet: BYTES 5/136 (2 words differ) (tools/try_func.py func_L01_004502B8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    union { vu0_q q; f32 x; } sum;
    vu0_q products = vu0_mul(a, b);
    s32 acc;

    sum.q = vu0_sum_acc(products, vu0_ones(), acc);
    return vu0_read_x(sum.q);
}

static __inline__ void take(vu0_q *place, const vu0_q *by) {
    *place = vu0_sub_xyz(*place, *by);
}

static __inline__ void give(vu0_q *place, const vu0_q *by) {
    *place = vu0_add_xyz(*place, *by);
}

static __inline__ vu0_q between(vu0_q a, vu0_q b) {
    return vu0_sub_xyz(b, a);
}

/* Keeps two linked places the rest length apart: moves each one that is free by half of the error. */
void func_L01_004502B8(vu0_q *a, vu0_q *b, s32 move_a, s32 move_b, f32 square) {
    vu0_q apart = between(*a, *b);
    vu0_q step;
    f32 share = square / (dot(apart, apart) + square) - 0.5f;

    step = vu0_scale_xyz(apart, vu0_float_x(share));
    if (move_a) {
        take(a, &step);
    }
    if (move_b) {
        give(b, &step);
    }
}
