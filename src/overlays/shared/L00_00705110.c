/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern f32 D_0021DDF4;

void func_L00_00705110(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, u8 *arg4) {
    s32 value0;
    s32 value1;
    f32 scalar2;
    vu0_q vec3;

    value0 = *(s32 *)(arg3);
    value1 = *(s32 *)(arg4);
    scalar2 = D_0021DDF4;
    vec3 = vu0_sub_xyz(*(vu0_q *)(arg2), *(vu0_q *)(arg1));
    *(vu0_q *)(arg0) = vec3;
    *(vu0_q *)(arg0) = vu0_scale_f(vec3, (1.0f / ((f32)((value1 - value0)) / (scalar2 * 1000.0f))));
}
