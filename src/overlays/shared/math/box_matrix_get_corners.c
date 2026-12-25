/* cflags: -mvu0-use-vf0-vf6 -fno-cse-skip-blocks */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Turns the two opposite corners (1, 1, 1) and (-1, -1, -1) of a unit box by a matrix, moves them by its last row and
   writes their x, y and z, each where the caller gives a place for it. */
void box_matrix_get_corners(const vu0_q *m, f32 *x0, f32 *x1, f32 *y0, f32 *y1, f32 *z0, f32 *z1) {
    s32 acc;
    vu0_q high = vu0_pack(vu0_pair_const(0x3F800000, 0x3F800000), vu0_pair_const(0x3F800000, 0x3F800000));
    vu0_q low = vu0_pack(vu0_pair_const(0xBF800000, 0xBF800000), vu0_pair_const(0xBF800000, 0x3F800000));
    vu0_q top, bottom, top_z, bottom_z;

    if (m) {
        vu0_turn_rows_self(high, m[0], m[1], m[2], acc);
        top = vu0_add_xyz(high, m[3]);
        top_z = top;
        vu0_turn_rows_self(low, m[0], m[1], m[2], acc);
        bottom = vu0_add_xyz(low, m[3]);
        bottom_z = bottom;
        if (x0) {
            *x0 = vec_x(bottom);
        }
        if (x1) {
            *x1 = vec_x(top);
        }
        if (y0) {
            *y0 = vec_y(bottom);
        }
        if (y1) {
            *y1 = vec_y(top);
        }
        if (z0) {
            *z0 = vec_z(bottom_z);
        }
        if (z1) {
            *z1 = vec_z(top_z);
        }
    }
}
