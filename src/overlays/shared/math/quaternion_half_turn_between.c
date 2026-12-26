/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 fast_asin(f32);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* A unit axis and half an angle as a quaternion. */
static __inline__ void half_turn(vu0_q *axis, f32 half) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(half, pair, vf15);
    *axis = vu0_scale_xyz(*axis, vu0_float_x(pair[0]));
    *axis = vu0_set_w(*axis, vu0_w_float(pair[1]));
}

/* The quaternion that turns one direction halfway into another; unit says that both have length 1. */
vu0_q quaternion_half_turn_between(void *context, vu0_q from, vu0_q to, s32 unit) {
    vu0_q axis;
    f32 cosine;
    f32 half;
    s32 acc;

    {
        vu0_q saved[1];

        saved[0] = vu0_sum_acc(vu0_mul(from, to), vu0_ones(), acc);
        cosine = vu0_read_x(saved[0]);
    }
    axis = vu0_cross_acc(to, from, to, acc);
    vu0_normalize(&axis);
    if (!unit) {
        f32 size = length(from) * length(to);

        if (size == 0.0f) {
            return vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
        }
        cosine = cosine / size;
    }
    half = (1.5707964f - fast_asin(cosine)) * 0.5f;
    half_turn(&axis, half);
    return axis;
}
