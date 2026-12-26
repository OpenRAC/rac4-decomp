/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x5C0];
    vu0_q front;
    u8 pad5D0[0x14B0];
    vu0_q position;
} LaunchShip;

extern f32 math_cos(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A vector turned around an axis. */
static __inline__ vu0_q turn_about(const vu0_q *in, vu0_q axis, f32 angle) {
    vu0_q quat;
    vu0_q unit = axis;
    vu0_q v = *in;
    vu0_q *turn = &quat;

    vu0_normalize(&unit);
    *turn = vu0_axis_quat(unit, angle * 0.5f);
    return vu0_spin_back(v, vu0_scale_root2(quat));
}

/* The cross product a x b. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ s32 less(f32 a, f32 b) {
    return a < b;
}

/* The direction from a point to the ship, held within an angle of the ship's own direction, at a given length. */
void homing_rocket_get_launch_direction(LaunchShip *ship, vu0_q *out, vu0_q *from, f32 length, f32 unused, f32 angle) {
    *out = vu0_sub_xyz(ship->position, *from);
    *out = unit_of(*out);
    if ((u8)less(dot(*out, ship->front), math_cos(angle))) {
        vu0_q turned = turn_about(&ship->front, cross(ship->front, *out), angle);

        *out = turned;
        *out = vu0_resize_at(&turned, length);
    } else {
        *out = vu0_scale_xyz(*out, vu0_float_x(length));
    }
}
