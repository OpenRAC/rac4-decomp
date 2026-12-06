#include "common.h"
#include "vu0.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L00_005F53C8(u8 *, vu0_q, s32, f32, f32);

/* Forward arg0+0x10 and planar angle to arg1 into func_L00_005F53C8 with mode 1. */
void func_L01_005AB608(u8 *arg0, vu0_q arg1) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);

    func_L00_005F53C8(arg0, v, 1, 0.0f, func_L00_005BCEC8(vec_x(arg1) - vec_x(v), vec_y(arg1) - vec_y(v)));
}
