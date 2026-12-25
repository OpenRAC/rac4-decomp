/* Not matching yet: BYTES 36/1024 (26 words differ) (tools/try_func.py func_0045BFA0 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

extern s32 D_002212C0[2];
extern vu0_q D_00229BC0;
extern vu0_q D_00229BE0[3];
f32 *D_0021ED80 = 0;
extern void func_00476158(f32 *, f32, f32, f32, f32);

/* The quaternion of a turn about an axis, given the sine of half the angle. */
#define quat_of_sine(quat, axis, unit, sine) \
    { \
        f32 sine_ = (sine); \
        vu0_q sum_, w_, r_; \
        unit = axis; \
        axis = vu0_mul(unit, unit); \
        sum_ = vu0_sum4_own(axis, acc); \
        w_ = vu0_w_float(sqrt_asm(1.0f - sine_ * sine_)); \
        r_ = vu0_resize4_sum(unit, sine_, sum_); \
        axis = r_; axis = vu0_set_w(axis, vu0_w_float(vec_w_r(w_))); \
    }

/* Turns the three rows of m by the quaternion q. */
static __inline__ void spin_basis(vu0_q *m, vu0_q q, vu0_q *rows) {
    vu0_q x, y, z;
    s32 acc;

    vu0_quat_rows_held(rows, q, acc);
    x = m[0];
    y = m[1];
    z = m[2];
    m[0] = vu0_turn_row(x, rows[0], rows[1], rows[2], acc);
    m[1] = vu0_turn_row(y, rows[0], rows[1], rows[2], acc);
    m[2] = vu0_turn_row(z, rows[0], rows[1], rows[2], acc);
}

static __inline__ vu0_q row2(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}
static __inline__ vu0_q cross_at(const vu0_q *a, const vu0_q *b) {
    vu0_q x = *a, y = *b;
    return vu0_cross_xyz(x, y, x);
}

/* The matrix of three turns, about x, y and z. */
static __inline__ void angles_matrix(vu0_q *m, const f32 *angles) {
    f32 a[2];
    f32 sxsy, cxsy, sx, cx, sy, cy, sz, cz;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angles[0], vf15);
    sx = vec_x(lanes);
    cx = vec_x(__builtin_prot3w(lanes));
    a[0] = sx;
    a[1] = cx;
    lanes = vu0_call_c60(angles[1], vf15);
    sy = vec_x(lanes);
    cy = vec_x(__builtin_prot3w(lanes));
    a[0] = sy;
    a[1] = cy;
    lanes = vu0_call_c60(angles[2], vf15);
    sz = vec_x(lanes);
    cz = vec_x(__builtin_prot3w(lanes));
    a[0] = sz;
    a[1] = cz;
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = row2(cy * cz, cy * sz, -sy);
    m[1] = row2(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = row2(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

#define ROWS(acc) \
    vu0_q x = by[0], y = by[1], z = by[2]; \
    out[0] = vu0_turn_row(m[0], x, y, z, acc); \
    out[1] = vu0_turn_row(m[1], x, y, z, acc); \
    out[2] = vu0_turn_row(m[2], x, y, z, acc);
static __inline__ void rows_by(vu0_q *out, const vu0_q *m, const vu0_q *by, s32 *acc) {
    ROWS(*acc)
}
static __inline__ void rows_by1(vu0_q *out, const vu0_q *m, const vu0_q *by) {
    s32 acc;
    ROWS(acc)
}
static __inline__ void rows_by2(vu0_q *out, const vu0_q *m, const vu0_q *by) {
    vu0_q a = m[0], b = m[1], c = m[2];
    vu0_q x = by[0], y = by[1], z = by[2];
    s32 acc;
    a = vu0_turn_row(a, x, y, z, acc);
    b = vu0_turn_row(b, x, y, z, acc);
    c = vu0_turn_row(c, x, y, z, acc);
    out[0] = a;
    out[1] = b;
    out[2] = c;
}

/* Turns the camera's axes until the first one, tilted by three set angles, looks at the target: at once, or by a turn that speeds up and slows down. */
void func_0045BFA0(f32 *speed, s32 at_once) {
    vu0_q rows[3];
    vu0_q wanted[3];
    vu0_q angles[3];
    vu0_q x, y, z;
    s32 acc;
    vu0_q view;
    vu0_q axis;
    f32 half;
    u32 where;
    vu0_q *out;
    vu0_q unit; 

    view = vu0_sub_xyz(D_00229BC0, *(vu0_q *)D_002212C0);
    view = unit_of(view);
    angles_matrix(angles, D_0021ED80);
    x = D_00229BE0[0];
    y = D_00229BE0[1];
    z = D_00229BE0[2];
    wanted[0] = vu0_turn_row(angles[0], x, y, z, acc);
    wanted[1] = vu0_turn_row(angles[1], x, y, z, acc);
    wanted[2] = vu0_turn_row(angles[2], x, y, z, acc);
    axis = vu0_cross_acc(wanted[0], view, wanted[0], acc);
    half = sqrt_asm(vec_x(vu0_to_quad(vu0_sum4_own(vu0_square(axis), acc)))) * 0.5f;
    if (at_once) {
        quat_of_sine(quat, axis, unit, -half);
    } else {
        func_00476158(speed, half, 0.00058177643f, 0.00058177643f, 0.052359883f);
        quat_of_sine(quat, axis, unit, -*speed);
    }
    spin_basis(D_00229BE0, axis, rows);
}
