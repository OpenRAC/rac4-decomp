/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 fast_asin(f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* Returns the angle in radians between two vectors, as a quarter turn minus the arc sine of
   their cosine. With unit set they are taken to have length 1; otherwise a zero-length vector
   gives 0. */
f32 vector_angle_between(void *owner, vu0_q a, vu0_q b, s32 unit_vectors) {
    f32 cosine = dot(a, b);

    if (unit_vectors == 0) {
        f32 size = length_of(a) * length_of(b);

        if (size == 0.0f) {
            return 0.0f;
        }
        cosine /= size;
    }
    return 1.5707964f - fast_asin(cosine);
}
