/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern void math_spring_velocity(f32 *, f32, f32, f32, f32);

static __inline__ f32 length_of(vu0_q to) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q sq = vu0_square(to);
    ones = vu0_sum_xyz(sq, ones);
    ones = vu0_sqrt(ones, saved);
    return vu0_read_x(saved[1]);
}

/* Springs a position towards a target by a sprung rate and returns the distance left; snaps when close. */
f32 vector_spring(vu0_q *position, vu0_q *target, f32 *rate, f32 gain, f32 damping, f32 cap) {
    vu0_q to;
    f32 distance, left;
    {
        vu0_q pos = *position;
        to = *target;
        __asm__("vsub.xyz %0, %0, %1" : "+j"(to) : "j"(pos));
        distance = length_of(to);
    }
    math_spring_velocity(rate, distance, gain, damping, cap);
    {
        to = vu0_resize_at(&to, *rate);
        *position = vu0_add_xyz(*position, to);
    }
    left = distance - *rate;
    if (__builtin_fabsf(left) < cap * 0.01f) {
        *position = *target;
        *rate = 0.0f;
        return *rate;
    }
    return left;
}
