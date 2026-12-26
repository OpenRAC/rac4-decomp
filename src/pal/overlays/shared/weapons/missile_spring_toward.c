/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 drag;
    f32 push;
} Spring;

extern vu0_q vector_limit_length(vu0_q, f32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* Moves a point towards a target: the speed across the way is damped, the speed along it grows. */
void missile_spring_toward(Spring *spring, vu0_q *target, vu0_q *position, vu0_q *velocity, f32 rate, f32 step) {
    vu0_q way = vu0_sub_xyz(*target, *position);
    f32 distance = length_of(way);
    f32 along;

    vu0_normalize(&way);
    along = dot(*velocity, way);
    *velocity = scaled(vu0_copy(vu0_sub_xyz(*velocity, scaled(way, along))), 1.0f - rate * 0.011999965f);
    if (distance < 15.0f) {
        f32 near = distance / 15.0f;

        *velocity = vector_limit_length(*velocity, spring->drag * step * (near * near));
    }
    *velocity = vu0_add_xyz(*velocity, scaled(way, along + spring->push * rate));
    *velocity = vector_limit_length(*velocity, spring->drag * step);
    *position = vu0_add_xyz(*position, *velocity);
}
