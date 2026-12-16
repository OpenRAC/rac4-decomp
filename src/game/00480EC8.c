#include "common.h"
#include "vu0.h"

extern f32 func_004539F0(f32, f32);
extern s32 func_0047F8A0(void *, vu0_q, s32, f32, f32);

/* Forward arg1 and planar angle from arg0+0x10 to arg1 into func_0047F8A0 with mode 0. */
void func_00480EC8(u8 *arg0, vu0_q arg1, f32 arg2) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);

    func_0047F8A0(arg0, arg1, 0, arg2, func_004539F0(vec_x(arg1) - vec_x(v), vec_y(arg1) - vec_y(v)));
}
