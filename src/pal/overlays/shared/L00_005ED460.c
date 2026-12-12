/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "vu0.h"

void func_L00_005ED460(u8 *arg0, u8 *arg1, u8 *arg2, f32 f0) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q vec1;
    vu0_q ones;
    vu0_q vec3;
    vu0_q vec4;
    vu0_q vec5;
    vu0_q vec6;
    vu0_q vec7;

    vec1 = *(vu0_q *)(arg2);
    ones = vu0_ones();
    vec3 = vu0_copy(ones);
    vec4 = vu0_sum_scheduled_xyz(vu0_mul(vec1, vec1), ones);
    vu0_unit_direction_read_first((vu0_q *)(scratch + 0x20), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10), vec4, vec1);
    vec5 = *(vu0_q *)(arg1);
    vec6 = *(vu0_q *)(scratch + 0x20);
    vec7 = vu0_reduce_xyz(vu0_mul(vec6, vec5), vec3);
    *(vu0_q *)(scratch) = vec7;
    *(vu0_q *)(arg0) = vu0_sub_xyz(vec5, vu0_scale_f(vec6, (vec_x(vec7) * f0)));
}
