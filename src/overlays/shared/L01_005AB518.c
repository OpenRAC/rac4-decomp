#include "common.h"
#include "vu0.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L00_005F53C8(u8 *, vu0_q, s32, f32, f32);

/* Forward arg1 and planar angle from arg0+0x10 to arg2 into func_L00_005F53C8. */
void func_L01_005AB518(u8 *arg0, vu0_q arg1, vu0_q arg2, f32 arg3) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);

    func_L00_005F53C8(arg0, arg1, 1, arg3, func_L00_005BCEC8(vec_x(arg2) - vec_x(v), vec_y(arg2) - vec_y(v)));
}
