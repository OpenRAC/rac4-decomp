/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 yaw;
    f32 pitch;
    f32 distance;
} Aim;

extern f32 func_00453958(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q dot_x(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return sum;
}

static __inline__ vu0_q root_of(vu0_q sum) {
    vu0_q saved[2];
    return vu0_sqrt(sum, saved);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    return vu0_read_x(dot_x(a, b));
}

static __inline__ vu0_q length_into(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());

    saved[1] = vu0_sqrt_slot_into(sum, saved, sum);
    return saved[1];
}

static __inline__ vu0_q keep(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return sum;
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
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* The yaw, pitch and distance of a point as seen from a place with three axes. */
void camera_get_orbit_angles(Aim *orbit, vu0_q *target, vu0_q *origin, vu0_q *forward, vu0_q *side, vu0_q *up) {
    vu0_q at = *origin, way = vu0_sub_xyz(*target, at);
    vu0_q flat = vu0_sub_xyz(way, vu0_resize_at(up, dot(way, *up)));
    vu0_q ahead;
    vu0_q unit;
    f32 angle, along, length;
    s32 acc;

    along = vu0_read_x(keep(vu0_sum_acc(vu0_mul(*forward, flat), vu0_ones(), acc)));
    length = vu0_read_x(root_of(vu0_sum_acc(vu0_mul(flat, flat), vu0_ones(), acc)));

    if (length == 0.0f) {
        length = 0.0001f;
    }
    along = along / length;
    angle = 1.5707964f - func_00453958(along);
    unit = unit_of(flat);
    if (dot(*side, unit) < 0.0f) {
        angle = -angle;
    }
    orbit->yaw = angle;
    turn_about(&ahead, *forward, *up, angle);
    along = vu0_read_x(keep(vu0_sum_acc(vu0_mul(ahead, way), vu0_ones(), acc)));
    length = vu0_read_x(root_of(vu0_sum_acc(vu0_mul(way, way), vu0_ones(), acc)));
    if (length == 0.0f) {
        length = 0.0001f;
    }
    along = along / length;
    angle = -(1.5707964f - func_00453958(along));
    unit = unit_of(way);
    if (dot(*up, unit) < 0.0f) {
        angle = -angle;
    }
    orbit->pitch = angle;
    vu0_store_x(&orbit->distance, length_into(way));
}
