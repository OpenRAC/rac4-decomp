/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern void copy_aligned(void *, const void *, u32);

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

/* Rotates the three rows of a matrix half way from its third row toward a direction, and copies
   the rotation rows to the last argument when it is given. */
void matrix_turn_half_toward(vu0_q *matrix, vu0_q direction, void *rotation_out) {
    vu0_q rows[3];
    vu0_q half, x, y, z;
    f32 len;
    s32 state, acc;

    half = unit_of(direction);
    half = vu0_scale_xyz(vu0_cross_xyz(half, matrix[2], half), vu0_const_x(0x3F000000));
    len = length_of(half);
    x = matrix[0];
    y = matrix[1];
    z = matrix[2];
    half = vu0_set_w(half, vu0_w_float(-sqrt_asm(1.0f - len * len)));
    vu0_quat_rows(rows, half, state, acc);
    matrix[0] = vu0_quat_turn_row(x, state, acc);
    matrix[1] = vu0_quat_turn_row(y, state, acc);
    matrix[2] = vu0_quat_turn_row(z, state, acc);
    if (rotation_out != 0) copy_aligned(rotation_out, rows, 0x30);
}
