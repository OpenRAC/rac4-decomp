/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern void math_approach(f32 *, f32, f32);

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xyz(vu0_mul(v, v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Reflects the velocity off the surface normal and, on floor, takes off part of the speed. Returns 0 once none is left. */
s32 vector_bounce_off_surface(vu0_q *v, vu0_q *normal, vu0_q *up, f32 loss, f32 min_loss) {
    f32 speed;
    f32 drop;

    *v = vector_reflect_off_plane(*v, *normal);
    speed = length(*v);
    if (0.7f < dot(*up, *normal)) {
        drop = speed * loss;
        drop = drop < min_loss ? min_loss : drop;
        math_approach(&speed, 0.0f, drop);
        *v = vu0_resize_copy(*v, speed);
    }
    return speed != 0.0f;
}
