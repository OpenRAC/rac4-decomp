#include "common.h"

#include "vu0.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L01_005AAF80(u8 *, vu0_q, f32, f32, f32);

/* Forward arg1, the two floats and the planar angle from arg0+0x10 to arg2 into func_L01_005AAF80. */
void func_L01_005AB3F8(u8 *arg0, vu0_q arg1, vu0_q arg2, f32 arg3, f32 arg4) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);

    func_L01_005AAF80(arg0, arg1, arg3, arg4, func_L00_005BCEC8(vec_x(arg2) - vec_x(v), vec_y(arg2) - vec_y(v)));
}
