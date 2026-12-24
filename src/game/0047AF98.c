/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

extern void func_00453718(void *, const void *, u32);

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
    return vu0_read_x(root);
}

/* Turns the three rows of m half way from the last row towards dir; out gets the turn. */
void func_0047AF98(vu0_q *m, vu0_q dir, void *out) {
    vu0_q rows[3];
    vu0_q half, x, y, z;
    f32 len;
    s32 state, acc;

    half = unit_of(dir);
    half = vu0_scale_xyz(vu0_cross_xyz(half, m[2], half), vu0_const_x(0x3F000000));
    len = length_of(half);
    x = m[0];
    y = m[1];
    z = m[2];
    half = vu0_set_w(half, vu0_w_float(-sqrt_asm(1.0f - len * len)));
    vu0_quat_rows(rows, half, state, acc);
    m[0] = vu0_quat_turn_row(x, state, acc);
    m[1] = vu0_quat_turn_row(y, state, acc);
    m[2] = vu0_quat_turn_row(z, state, acc);
    if (out != 0) func_00453718(out, rows, 0x30);
}
