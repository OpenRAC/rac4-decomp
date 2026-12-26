/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);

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

/* Two random vectors; the second row is the first turned around the other vector by a random angle. */
void beam_swing_randomize(vu0_q *m) {
    vu0_q axis;

    vector_random_speed(&axis, 1.0f, 1.0f);
    vector_random_speed(m, 0.7f, 0.7f);
    turn_about(&m[1], m[0], axis, rand_range(1.25f, 2.0f));
    m[0] = vu0_set_w(m[0], vu0_w_bits(0));
}
