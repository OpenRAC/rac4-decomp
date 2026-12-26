/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x5C0];
    vu0_q front;
    u8 pad5D0[0x14B0];
    vu0_q position;
} LaunchShip;

typedef struct {
    u8 value;
} Flag;

extern f32 math_cos(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back_own(in, vu0_scale(quat, vu0_root2_x()));
}

/* A vector scaled to a length in place. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

/* Whether a is less than b, as a byte. */
static __inline__ u8 less(f32 a, f32 b) {
    Flag flag;

    flag.value = a < b;
    return flag.value;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The cross product of two vectors, with the w of the second. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    vu0_cross_onto(&b, a);
    return b;
}

/* The direction from a point to the ship, held within an angle of the ship's own direction, at a given length. */
void homing_rocket_get_launch_direction(LaunchShip *ship, vu0_q *out, vu0_q *from, f32 length, f32 unused, f32 angle) {
    *out = vu0_sub_xyz(ship->position, *from);
    *out = unit_of(*out);
    if (less(dot(*out, ship->front), math_cos(angle))) {
        turn_about(out, ship->front, cross(ship->front, *out), angle);
        set_length(out, length);
    } else {
        *out = vu0_scale_xyz(*out, vu0_float_x(length));
    }
}
