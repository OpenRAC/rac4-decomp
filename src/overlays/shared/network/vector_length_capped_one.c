/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Returns the length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q product = vu0_square(v);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(product, weight), saved));
}

/* Returns the length of a vector, at most 1. */
f32 vector_length_capped_one(s32 unused, const vu0_q *vector) {
    f32 length = length_of(*vector);

    f32 limit = 1.0f;

    length = limit < length ? limit : length;
    return length;
}
