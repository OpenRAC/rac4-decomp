/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0_fixed.h"
#include "names/pal/levels.h"

/* Transforms the corners (1, 1, 1) and (-1, -1, -1) of a unit box by a matrix and stores the x,
   y and z of each result wherever a pointer is given. */
/*
 * The box from (-1, -1, -1) to (1, 1, 1) behind the matrix m: its two corners,
 * one float at a time, each only where the caller wants it.
 * The one-pass block round the turn is needed for the exact registers: the
 * first cse pass stops at its end, so x and y read the copies p and q.
 */
void box_matrix_get_corners(vu0_q *m, f32 *x0, f32 *x1, f32 *y0, f32 *y1, f32 *z0, f32 *z1) {
    u64 ones = vu0_pair_const(0x3F800000, 0x3F800000);
    vu0_q high = vu0_pack(ones, ones);
    vu0_q low = vu0_pack(vu0_pair_const(0xBF800000, 0xBF800000), vu0_pair_const(0xBF800000, 0x3F800000));

    if (m != 0) {
        vu0_q p, q;

        do {
            s32 acc;
            vu0_q a = vu0_add_xyz(vu0_turn4_row(high, m[0], m[1], m[2], vu0_unit_r(), acc), m[3]);
            vu0_q b = vu0_add_xyz(vu0_turn4_row(low, m[0], m[1], m[2], vu0_unit_r(), acc), m[3]);

            p = a;
            q = b;
        } while (0);
        if (x0 != 0) *x0 = vec_x(q);
        if (x1 != 0) *x1 = vec_x(p);
        if (y0 != 0) *y0 = vec_y(q);
        if (y1 != 0) *y1 = vec_y(p);
        if (z0 != 0) *z0 = vec_z(q);
        if (z1 != 0) *z1 = vec_z(p);
    }
}
