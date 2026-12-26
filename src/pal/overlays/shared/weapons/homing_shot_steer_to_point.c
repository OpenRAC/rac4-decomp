/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x18];
    f32 max_speed;
    f32 accel;
} HomingShotMover;

extern vu0_q vector_limit_length(vu0_q, f32);

/* The scalar product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Whether a vector is shorter than half of the top speed. */
static __inline__ s32 is_slow(HomingShotMover *mover, vu0_q v, f32 step) {
    return length_of(v) < mover->max_speed * step * 0.5f;
}

/* Gives a vector a new length. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

/* Moves a point towards a target for one step: the part of its velocity across the way is damped, the speed is
   limited near the target, and never falls below half of the top speed. */
void homing_shot_steer_to_point(HomingShotMover *mover, vu0_q *target, vu0_q *position, vu0_q *velocity, f32 scale, f32 step) {
    vu0_q way = vu0_sub_xyz(*target, *position);
    f32 distance = length_of(way);
    f32 along;

    vu0_normalize(&way);
    along = dot(*velocity, way);
    *velocity = vu0_sub_xyz(*velocity, vu0_scale_xyz(way, vu0_float_x(along)));
    *velocity = vu0_scale_xyz(*velocity, vu0_float_x(1.0f - scale * 0.011999965f));
    if (distance < 20.0f) {
        f32 near = distance / 20.0f;

        *velocity = vector_limit_length(*velocity, mover->max_speed * step * (near * near));
    }
    *velocity = vu0_add_xyz(*velocity, vu0_scale_xyz(way, vu0_float_x(along + mover->accel * scale)));

    if ((u8)is_slow(mover, *velocity, step)) {
        set_length(velocity, mover->max_speed * step * 0.5f);
    } else {
        *velocity = vector_limit_length(*velocity, mover->max_speed * step);
    }
    *position = vu0_add_xyz(*position, *velocity);
}
