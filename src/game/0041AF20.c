/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "vu0.h"

extern void func_0041ADF0(u8 *, u8 *, f32);

void func_0041AF20(u8 *arg0) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q ones;
    vu0_q vec2;
    u8 *ptr3;
    vu0_q vec4;
    vu0_q vec5;
    vu0_q vec6;

    ones = vu0_ones();
    vec2 = vu0_copy(ones);
    ptr3 = *(u8 **)(arg0 + 0xAC);
    vec4 = *(vu0_q *)(ptr3 + 0x60);
    vec5 = vu0_sum_xyz(vu0_mul(vec4, vec4), ones);
    vu0_unit_direction((vu0_q *)(scratch + 0x20), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10), vec5, vec4);
    vec6 = vu0_reduce_xyz(vu0_mul(*(vu0_q *)(ptr3 + 0x40), *(vu0_q *)(scratch + 0x20)), vec2);
    *(vu0_q *)(scratch) = vec6;
    func_0041ADF0(arg0, (ptr3 + 0x40), -(vec_x(vec6)));
}
