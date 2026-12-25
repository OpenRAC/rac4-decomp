/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 func_00453958(f32);
extern f32 camera_spring_angle(f32 *, f32, f32, f32, f32, f32);

/* The square root of a sum of squares. */
static __inline__ f32 root_of(vu0_q sum) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The x lane of a sum, which also goes to memory. */
static __inline__ f32 sum_of(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Cross product, up x side. */
static __inline__ vu0_q cross(vu0_q up, vu0_q side) {
    return vu0_cross_xyz(side, up, side);
}

static __inline__ void set(vu0_q *out, vu0_q v) {
    *out = v;
}

static __inline__ vu0_q cross_at(const vu0_q *up, const vu0_q *side) {
    return cross(*up, *side);
}

/* Turns a direction towards a target by a sprung step and returns the rotation if wanted. A
   target almost straight behind turns about the given axis; a close one in front uses stiffer
   settings. */
void vector_spring_toward(vu0_q origin, vu0_q *direction, vu0_q target, f32 *state, f32 low, f32 high, f32 rate, vu0_q axis,
                        f32 near_distance, vu0_q *rotation_out) {
    vu0_q offset, turn;
    s32 acc;
    f32 length, product, lengths, angle, half;

    offset = vu0_copy(vu0_sub_xyz(target, origin));
    length = root_of(vu0_sum_acc(vu0_mul(offset, offset), vu0_ones(), acc));
    if (length == 0.0f) {
        return;
    }
    set(&turn, vu0_cross_acc(offset, *direction, offset, acc));
    product = sum_of(vu0_sum_acc(vu0_mul(*direction, offset), vu0_ones(), acc));
    lengths = root_of(vu0_sum_acc(vu0_mul(*direction, *direction), vu0_ones(), acc)) *
              root_of(vu0_sum_acc(vu0_mul(offset, offset), vu0_ones(), acc));
    if (lengths == 0.0f) {
        return;
    }
    angle = 1.5707964f - func_00453958(product / lengths);
    if (angle > 2.8797932f) {
        turn = cross(*direction, cross_at(&axis, direction));
    } else if (length < near_distance && angle < 1.5707964f) {
        high = 1.0f;
        low = 0.5f;
    }
    half = camera_spring_angle(state, 0.0f, angle, low, high, rate) * 0.5f;
    {
        vu0_q rotation;

        rotation = vu0_resize_at(&turn, math_sin(half));
        rotation = vu0_set_w(rotation, vu0_w_float(math_cos(half)));
        *direction = vu0_spin(*direction, vu0_scale(rotation, vu0_root2_x()));
        if (rotation_out != 0) {
            *rotation_out = rotation;
        }
    }
}
