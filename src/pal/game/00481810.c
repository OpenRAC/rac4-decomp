#include "common.h"
#include "vu0.h"

extern f32 func_00454208(f32, f32);
extern void func_004801E8(u8 *, vu0_q, s32, f32, f32);

/* Forward arg1 and planar angle from arg0+0x10 to arg1 into func_004801E8 with mode 0. */
void func_00481810(u8 *arg0, vu0_q arg1, f32 arg2) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);

    func_004801E8(arg0, arg1, 0, arg2, func_00454208(vec_x(arg1) - vec_x(v), vec_y(arg1) - vec_y(v)));
}
