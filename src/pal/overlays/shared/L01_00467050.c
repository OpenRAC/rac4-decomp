/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

extern void func_L01_005DB138(u8 *, s32, u8 *);

void func_L01_00467050(s32 arg0, vu0_q arg1, u8 *arg2, u8 *arg3) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q vec1;
    f32 scalar2;
    vu0_q vec3;
    vu0_q vec4;
    f32 scalar5;

    *(vu0_q *)(scratch + 0x20) = arg1;
    func_L01_005DB138((scratch + 0x10), arg0, (scratch + 0x20));
    vec1 = *(vu0_q *)(scratch + 0x10);
    scalar2 = *(f32 *)(arg3);
    vec3 = vu0_sub_xyz(vec1, *(vu0_q *)(scratch + 0x20));
    vec4 = vu0_dot_xyz(vec3, vec3);
    scalar5 = vu0_read_x(vec4);
    *(vu0_q *)(scratch) = vec4;
    if ((scalar5 < scalar2) != 0) {
        *(f32 *)(arg3) = scalar5;
        *(vu0_q *)(arg2) = vec1;
    }
}
