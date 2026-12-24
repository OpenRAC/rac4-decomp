/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"

/* Keeps a sum in memory and reads it back as a float. */
static __inline__ f32 stored_x(vu0_q *slot, vu0_q sum) {
    *slot = sum;
    return vu0_read_x(sum);
}

/* The squared distance from a point to the segment from a to b; *nearest is the closest point on it. */
f32 func_L01_00414C58(vu0_q point, vu0_q a, vu0_q b, vu0_q *nearest) {
    vu0_q slot[1];
    s32 acc;
    vu0_q ones = vu0_ones();
    vu0_q along = vu0_sub_xyz(b, a);
    f32 t = stored_x(slot, vu0_sum_acc(vu0_mul(vu0_sub_xyz(point, a), along), ones, acc)) / stored_x(slot, vu0_sum_acc(vu0_mul(along, along), ones, acc));

    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    {
        vu0_q c = vu0_lerp_xyz(a, b, vu0_float_x(t));
        vu0_q d = vu0_sub_xyz(point, c);
        *nearest = c;
        return stored_x(slot, vu0_sum_acc(vu0_mul(d, d), ones, acc));
    }
}
