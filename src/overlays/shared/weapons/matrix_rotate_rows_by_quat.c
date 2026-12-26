/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Turns the three rows of a matrix by a quaternion. */
void matrix_rotate_rows_by_quat(vu0_q *out, const vu0_q *in, vu0_q q) {
    out[0] = vu0_spin(in[0], vu0_scale(q, vu0_root2_x()));
    out[1] = vu0_spin(in[1], vu0_scale(q, vu0_root2_x()));
    out[2] = vu0_spin(in[2], vu0_scale(q, vu0_root2_x()));
}
