/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 overlay_camera_focus[2];
extern vu0_q camera_position;
extern vu0_q camera_view_axes[3];
extern f32 overlay_camera_focus_angles[];
f32 *overlay_camera_focus_angles_ptr = overlay_camera_focus_angles;
extern void math_velocity_approach_accel(f32 *, f32, f32, f32, f32);

/* The vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A row of a matrix. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The matrix of three turns, about x, y and z. */
static __inline__ void angles_matrix(vu0_q *m, const f32 *angles) {
    f32 pair[2];
    f32 sxsy, cxsy, sx, cx, sy, cy, sz, cz;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angles[0], vf15);
    sx = vec_x(lanes);
    cx = vec_x(__builtin_prot3w(lanes));
    pair[0] = sx;
    pair[1] = cx;
    lanes = vu0_call_c60(angles[1], vf15);
    sy = vec_x(lanes);
    cy = vec_x(__builtin_prot3w(lanes));
    pair[0] = sy;
    pair[1] = cy;
    lanes = vu0_call_c60(angles[2], vf15);
    sz = vec_x(lanes);
    cz = vec_x(__builtin_prot3w(lanes));
    pair[0] = sz;
    pair[1] = cz;
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = row_of(cy * cz, cy * sz, -sy);
    m[1] = row_of(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = row_of(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/*
 * Makes turn, the vector of an axis, the quaternion of a turn about it, given the sine of half the angle. It works on the
 * function's variables: turn, row (the axis as it was), length and acc.
 */
#define quat_of_sine(sine) \
    { \
        f32 sine_ = (sine); \
        vu0_q sum_, w_; \
        row = turn; \
        turn = vu0_mul(row, row); \
        sum_ = vu0_sum4_own(turn, acc); \
        w_ = vu0_w_float(sqrt_asm(1.0f - sine_ * sine_)); \
        length = vu0_move_x(sine_); \
        turn = vu0_resize4_by(row, length, sum_); \
        turn = vu0_set_w(turn, vu0_w_float(vec_w_r(w_))); \
    }

/*
 * Turns the camera's axes until the first one, tilted by three set angles, looks at the target: at once, or by a turn that
 * speeds up and slows down.
 */
void overlay_camera_turn_to_focus(f32 *speed, s32 at_once) {
    vu0_q rows[3];
    vu0_q wanted[3];
    vu0_q angles[3];
    vu0_q x, y, z;
    vu0_q view, turn, row, length;
    s32 acc;
    f32 half;

    view = vu0_sub_xyz(camera_position, *(vu0_q *)overlay_camera_focus);
    view = unit_of(view);
    angles_matrix(angles, overlay_camera_focus_angles_ptr);
    x = camera_view_axes[0];
    y = camera_view_axes[1];
    z = camera_view_axes[2];
    wanted[0] = vu0_turn_row(angles[0], x, y, z, acc);
    wanted[1] = vu0_turn_row(angles[1], x, y, z, acc);
    wanted[2] = vu0_turn_row(angles[2], x, y, z, acc);
    turn = vu0_cross_acc(wanted[0], view, wanted[0], acc);
    half = sqrt_asm(vec_x(vu0_to_quad(vu0_sum4_own(vu0_square(turn), acc)))) * 0.5f;
    if (at_once) {
        quat_of_sine(-half);
    } else {
        math_velocity_approach_accel(speed, half, 0.0008377581f, 0.0008377581f, 0.06283186f);
        quat_of_sine(-*speed);
    }
    {
        vu0_q x, y, z;

        vu0_quat_rows_held(rows, turn, acc);
        x = camera_view_axes[0];
        y = camera_view_axes[1];
        z = camera_view_axes[2];
        row = vu0_turn_row(x, rows[0], rows[1], rows[2], acc);
        camera_view_axes[0] = row;
        camera_view_axes[1] = vu0_turn_row(y, rows[0], rows[1], rows[2], acc);
        camera_view_axes[2] = vu0_turn_row(z, rows[0], rows[1], rows[2], acc);
    }
}
