/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

/* Scales the four rows of a matrix by a factor, leaving each w as it is. */
void func_004FBA10(vu0_q *m, f32 factor) {
    vu0_q scale = vu0_float_x(factor);

    m[0] = vu0_scale_xyz(m[0], scale);
    m[1] = vu0_scale_xyz(m[1], scale);
    m[2] = vu0_scale_xyz(m[2], scale);
    m[3] = vu0_scale_xyz(m[3], scale);
}
