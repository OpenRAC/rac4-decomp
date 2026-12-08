#include "common.h"
#include "vu0.h"

extern f32 func_00454208(f32, f32);
extern void func_L01_005AF310(u8 *, vu0_q, f32, f32, f32);

/* Forward arg1, arg3, arg4 and the planar angle from arg0+0x10 to arg2 into func_L01_005AF310. */
void func_L01_005AF788(u8 *arg0, vu0_q arg1, vu0_q arg2, f32 arg3, f32 arg4) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);

    func_L01_005AF310(arg0, arg1, arg3, arg4, func_00454208(vec_x(arg2) - vec_x(v), vec_y(arg2) - vec_y(v)));
}
