/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern vu0_q camera_view_axes[3];
f32 D_0021EDBC = 40.0f;

/* The quaternion of a turn about a unit axis, given the sine of half the angle. */
static __inline__ vu0_q quat_of_sine(vu0_q unit, f32 sine) {
    vu0_q quat = unit;
    vu0_q axis = quat;
    vu0_q r, sum;
    s32 acc;

    sum = vu0_sum4_acc(vu0_mul(quat, quat), vu0_ones(), acc);
    quat = vu0_w_float(sqrt_asm(1.0f - sine * sine));
    r = vu0_resize4_sum(axis, sine, sum);
    return vu0_set_w(r, vu0_w_float(vec_w_r(quat)));
}

/* Turns the shared matrix about its first row by the stick's share of the turn rate. */
void overlay_camera_roll(f32 *stick) {
    vu0_q rows[3];
    vu0_q x, y, z, q;
    s32 state, acc;
    f32 angle = *stick * (D_0021EDBC * 0.017453292f * 0.0200000014f);

    q = quat_of_sine(camera_view_axes[0], angle);
    x = camera_view_axes[0];
    y = camera_view_axes[1];
    z = camera_view_axes[2];
    vu0_quat_rows(rows, q, state, acc);
    camera_view_axes[0] = vu0_quat_turn_row(x, state, acc);
    camera_view_axes[1] = vu0_quat_turn_row(y, state, acc);
    camera_view_axes[2] = vu0_quat_turn_row(z, state, acc);
}
