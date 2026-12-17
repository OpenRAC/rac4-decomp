/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

f32 func_00474E20(vu0_q arg0, vu0_q arg1, u8 *arg2, f32 f0, f32 f1) {
    union { vu0_q q; f32 x; } slot0;
    union { vu0_q q; f32 x; } slot1;
    f32 scalar2;
    vu0_q vec3;
    f32 scalar4;

    vec3 = vu0_sub_xyz(arg1, arg0);
    slot1.q = vu0_sqrt_x(&slot0.q, vu0_sum_xy(vu0_mul(vec3, vec3)));
    scalar4 = (vec_x(slot1.q) / f0);
    if (arg2 != 0) {
        *(f32 *)(arg2) = scalar4;
    }
    scalar2 = 0.0f;
    if ((scalar4 == 0.0f) == 0) {
        scalar2 = (-(((vec_z(arg0) - vec_z(arg1)) + ((f1 * (scalar4 * scalar4)) * 0.5f))) / scalar4);
    }
    return scalar2;
}
