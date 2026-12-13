/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -fno-schedule-insns */
#include "vu0.h"

extern void func_00525638(s32, u8 *, u8 *, f32);

f32 func_0051E780(s32 arg0, vu0_q arg1) {
    u8 scratch[0x20] __attribute__((aligned(16)));
    vu0_q vec1;
    u8 *ptr2;
    vu0_q vec3;
    vu0_q vec4;
    f32 scalar5;

    vec1 = vu0_from_quad(arg1);
    ptr2 = (scratch + 0x10);
    *(vu0_q *)(scratch + 0x10) = ((vu0_q)0);
    func_00525638(arg0, ptr2, ptr2, 1.0f);
    vec3 = *(vu0_q *)(scratch + 0x10);
    vec4 = vu0_sum_scheduled_xyz(vu0_mul(vec1, vec3), vu0_ones());
    scalar5 = vu0_read_x(vec4);
    *(vu0_q *)(scratch) = vec4;
    return scalar5;
}
