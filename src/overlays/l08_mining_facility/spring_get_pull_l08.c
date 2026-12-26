/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The way from one point to another. */
static __inline__ vu0_q way_to(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;

    return vu0_sub_xyz(*to, start);
}

/* The pull of a spring between two points: along the line from one to the other, by how much longer than its rest length it is. */
void spring_get_pull_l08(vu0_q *out, const vu0_q *from, const vu0_q *to, f32 strength, f32 rest) {
    f32 length = length_of(way_to(from, to));

    if (length < 5e-6f) {
        *out = 0;
    } else {
        vu0_q way = unit_of(way_to(from, to));

        *out = vu0_scale_xyz(way, vu0_float_x(strength * (length - rest)));
    }
}
