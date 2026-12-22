/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

void func_L01_004483F8(u8 *arg0) {
    u8 *ptr0;
    vu0_q vec1;
    vu0_q vec2;

    ptr0 = *(u8 **)(arg0 + 0xAC);
    vec1 = *(vu0_q *)(ptr0 + 0x80);
    *(vu0_q *)(ptr0 + 0x90) = *(vu0_q *)(arg0 + 0x10);
    vec2 = vu0_sub_xyz(*(vu0_q *)(ptr0 + 0x70), vu0_scale_xyz(vec1, vu0_scalar(0x3B360B61)));
    *(vu0_q *)(ptr0 + 0x70) = vec2;
    *(vu0_q *)(arg0 + 0x10) = vu0_add_xyz(*(vu0_q *)(arg0 + 0x10), vec2);
}
