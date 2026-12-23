/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern f32 func_L01_00594A10(f32, f32, f32);

/* Interpolates a position and three angles by t. */
void func_L07_0053F810(vu0_q *position, f32 *angles, vu0_q *p0, f32 *a0, f32 t, vu0_q *p1, f32 *a1) {
    vu0_q start = *p0;

    *position = vu0_add_xyz(start, vu0_scale_xyz(vu0_sub_xyz(*p1, start), vu0_float_x(t)));
    angles[2] = func_L01_00594A10(a0[2], a1[2], t);
    angles[1] = func_L01_00594A10(a0[1], a1[1], t);
    angles[0] = func_L01_00594A10(a0[0], a1[0], t);
}
