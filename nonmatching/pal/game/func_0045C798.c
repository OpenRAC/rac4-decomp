/* cflags: @divpad -mvu0-use-vf0-vf9 */
/* PAL near miss. SIZE ours 1020 / disc 1024.
 * Check: python3 tools/check_func.py --version pal func_0045C798 nonmatching/pal/game/func_0045C798.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

extern vu0_q D_002213C0;
extern vu0_q D_00229CC0;
extern vu0_q D_00229CE0[3];
extern f32 *D_0021EE00;
extern void func_00476A38(void *, f32, f32, f32, f32);

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q scaled4(vu0_q v, f32 length) {
    vu0_q unit = v;
    s32 acc;

    v = vu0_mul(unit, unit);
    v = vu0_sum4_own(v, acc);
    return vu0_resize4_sum(unit, length, v);
}

/* The quaternion of a turn about a unit axis, given the sine of half the angle. */
static __inline__ vu0_q quat_of_sine(vu0_q unit, f32 sine) {
    vu0_q w = vu0_w_float(sqrt_asm(1.0f - sine * sine));
    vu0_q r = scaled4(unit, sine);

    return vu0_set_w(r, vu0_w_float(vec_w_r(w)));
}



/* Turns the shared matrix so that its first row, after the angles of the view, looks at the target: at once, or by an
 * angle that speeds up and slows down. */
void func_0045C798(f32 *speed, s32 at_once) {
    vu0_q rows[3];
    vu0_q turned[3];
    vu0_q basis[3];
    vu0_q way, axis, row, y2, z2;
    vu0_q x, y, z;
    s32 state, acc;
    f32 angle;

    way = vu0_sub_xyz(D_00229CC0, D_002213C0);
    way = unit_of(way);
    euler_basis(basis, D_0021EE00);
    x = D_00229CE0[0];
    y = D_00229CE0[1];
    z = D_00229CE0[2];
    row = vu0_turn_row(basis[0], x, y, z, acc);
    y2 = vu0_turn_row(basis[1], x, y, z, acc);
    z2 = vu0_turn_row(basis[2], x, y, z, acc);
    turned[1] = y2;
    turned[2] = z2;
    turned[0] = row;
    axis = vu0_cross_acc(row, way, row, acc);
    angle = sqrt_asm(vec_x(vu0_to_quad(vu0_sum4_own(vu0_mul(axis, axis), acc)))) * 0.5f;
    if (at_once) {
        axis = quat_of_sine(axis, -angle);
    } else {
        func_00476A38(speed, angle, 0.0008377581f, 0.0008377581f, 0.06283186f);
        axis = quat_of_sine(axis, -*speed);
    }
    {
        vu0_q a = D_00229CE0[0], b = D_00229CE0[1], c = D_00229CE0[2];

        vu0_quat_rows(rows, axis, state, acc);
        a = vu0_quat_turn_row(a, state, acc);
        D_00229CE0[1] = vu0_quat_turn_row(b, state, acc);
        D_00229CE0[2] = vu0_quat_turn_row(c, state, acc);
        D_00229CE0[0] = a;
    }
}
