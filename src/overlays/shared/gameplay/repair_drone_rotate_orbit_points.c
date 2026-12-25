/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern vu0_q repair_drone_orbit_axes[];
extern vu0_q repair_drone_orbit_points[];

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
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* A vector scaled to a length in place. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_copy(*v, length);
}

/* Turns eight points around their own axes by 4 degrees and keeps each a quarter unit long. */
void repair_drone_rotate_orbit_points(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        turn_about(&repair_drone_orbit_points[i], repair_drone_orbit_points[i], repair_drone_orbit_axes[i], 0.06981317f);
        set_length(&repair_drone_orbit_points[i], 0.25f);
    }
}
