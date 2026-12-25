/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 func_00453958(f32);
extern f32 lerp_float(f32, f32, f32);

/* The length of v. */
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

/* Turns one direction towards another by a part of the angle between them, but by a least step; unit says that both have length 1, blend that the length goes over from one to the other. */
vu0_q func_004FE4E8(void *context, vu0_q from, vu0_q to, f32 part, f32 least, s32 unit, s32 blend) {
    vu0_q axis;
    vu0_q result;
    f32 cosine;
    f32 from_length;
    f32 to_length;
    f32 angle;
    s32 acc;

    axis = vu0_cross_acc(to, from, to, acc);
    vu0_normalize(&axis);
    {
        vu0_q saved[1];

        saved[0] = vu0_sum_acc(vu0_mul(from, to), vu0_ones(), acc);
        cosine = vu0_read_x(saved[0]);
    }
    if (!unit) {
        f32 size;

        from_length = length(from);
        to_length = length(to);
        size = from_length * to_length;
        if (size == 0.0f) {
            return to;
        }
        cosine = cosine / size;
    } else {
        from_length = to_length = 1.0f;
    }
    angle = 1.5707964f - func_00453958(cosine);
    if (least > 0.0f) {
        if (angle < least) {
            if (blend || unit) {
                result = to;
            } else {
                result = vu0_resize_own(to, from_length);
            }
            return result;
        }
        if (angle * part < least) {
            part = least / angle;
            angle = least;
        } else {
            angle = angle * part;
        }
    } else {
        angle = angle * part;
    }
    half_turn(&axis, angle * 0.5f);
    result = vu0_spin_acc(from, vu0_scale(axis, vu0_root2_x()), acc);
    if (blend && !unit) {
        result = vu0_resize_own(result, lerp_float(from_length, to_length, part));
    }
    return result;
}
