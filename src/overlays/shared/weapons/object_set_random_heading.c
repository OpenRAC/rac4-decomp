/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q axes[3];
} Object;

typedef struct {
    vu0_q q;
} Vector;

extern f32 rand_range(f32, f32);

/* The quaternion of a turn around a unit axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

/* The z axis. */
static __inline__ vu0_q axis_z(void) {
    Vector z[1];

    z[0].q = vu0_rotated_axis();
    return z[0].q;
}

/* Turns an object around z by a random angle. */
void object_set_random_heading(Object *object) {
    u32 where = (u32)object->axes;
    vu0_q *axes = (vu0_q *)where;
    vu0_q side, xy;
    f32 angle;

    axes[2] = axis_z();
    xy = vu0_pair_const_q(0x3F800000, 0);
    side = vu0_join(xy, vu0_pair_const_q(0, 0));
    angle = rand_range(0.0f, 180.0f) * 0.017453292f;
    object->axes[0] = vu0_spin_back(side, vu0_scale(axis_quat(axes[2], angle), vu0_root2_x()));
    axes[1] = vu0_cross_xyz(object->axes[0], axes[2], object->axes[0]);
}
