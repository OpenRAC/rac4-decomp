/* cflags: -mvu0-use-vf0-vf4 */
#include "vu0.h"

extern vu0_q D_L00_0023EB60;

s32 func_L00_0058D028(u8 *arg0, s32 arg1, u8 *arg2) {
    union { vu0_q q; f32 x; } slot0;

    if (arg1 != 1) {
        goto block23;
    }
    slot0.q = vu0_sum_scheduled_xyz(vu0_mul(vu0_sub_xyz(D_L00_0023EB60, *(vu0_q *)(arg2)), *(vu0_q *)(*(u8 **)(arg0 + 0x70) + 0x180)), vu0_ones());
    if ((vec_x(slot0.q) < 0.0f) != 0) {
        return 1;
    }
block23: ;
    return 0;
}
