/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

/* Keeps of the turn q only the part around an axis: x, y, z go along the axis' quaternion, made for the angle 0 and scaled to length
 * 1, and w comes from the unit length. */
void quaternion_keep_twist_about_axis(s32 unused, vu0_q *q, const vu0_q *axis) {
    vu0_q turn, unit, sum, root, out;
    f32 dot;
    s32 acc;

    turn = vu0_axis_quat(*axis, 0.0f);
    turn = vu0_unit4(turn, vu0_sum4_own(vu0_mul(turn, turn), acc));
    unit = vu0_copy(turn);
    turn = vu0_mul(turn, *q);
    dot = vec_x(vu0_to_quad(vu0_sum4_own(turn, acc)));
    sum = vu0_sum4_own(vu0_mul(unit, unit), acc);
    root = vu0_w_float(sqrt_asm(1.0f - dot * dot));
    out = vu0_resize4_sum(unit, dot, sum);
    *q = vu0_set_w(out, vu0_w_float(vec_w_r(root)));
}
