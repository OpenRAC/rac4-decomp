/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Moves a position towards a target by at most a step and returns the distance left. */
f32 vector_approach_point(vu0_q *position, const vu0_q *target, f32 step) {
    vu0_q delta;
    f32 distance, moved;

    delta = vu0_sub_xyz(*target, *position);
    moved = length(delta);
    distance = moved;
    moved = fmin_asm(moved, step);
    moved = fmax_asm(moved, -step);
    delta = vu0_resize_at(&delta, moved);
    *position = vu0_add_xyz(*position, delta);
    return distance - moved;
}
