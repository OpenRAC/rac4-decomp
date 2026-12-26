/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 fast_asin(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The angle at a corner between the lines to two other points. */
f32 points_corner_angle(vu0_q *a, vu0_q *corner, vu0_q *b) {
    vu0_q start = *corner;
    vu0_q to = vu0_sub_xyz(*b, start);
    vu0_q first = unit_of(vu0_sub_xyz(*a, start));
    vu0_q second = unit_of(to);

    return 1.5707964f - fast_asin(dot(first, second));
}
