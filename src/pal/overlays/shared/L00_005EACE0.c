/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

extern s32 func_004416B0(u8 *, u8 *, s32, s32, s32);

s32 func_L00_005EACE0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    union { vu0_q q; f32 x; } slot0;
    s32 value1;
    vu0_q vec2;
    vu0_q vec3;
    vu0_q vec4;
    s32 value5;

    vec2 = *(vu0_q *)(arg0);
    vec3 = *(vu0_q *)(arg1);
    vec4 = vu0_sub_xyz(vec3, vec2);
    slot0.q = vu0_dot_xyz(vec4, vec4);
    if ((vec_x(slot0.q) < 4096.0f) == 0) {
        value1 = 0;
    } else {
        value5 = func_004416B0(arg0, arg1, arg2, arg3, arg4);
        value1 = value5;
    }
    return value1;
}
