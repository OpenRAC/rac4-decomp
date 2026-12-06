#include "common.h"
#include "vu0.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L00_005F53C8(u8 *, vu0_q, s32, f32, f32);

/* Forward arg1 and planar angle from arg0+0x10 to arg1 into func_L00_005F53C8. */
void func_L01_005AB4A0(u8 *arg0, vu0_q arg1, f32 arg2) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);
    f32 x1 = vec_x(arg1);
    f32 y0 = vec_y(v);
    f32 x0 = vec_x(v);
    f32 y1 = vec_y(arg1);

    func_L00_005F53C8(arg0, arg1, 1, arg2, func_L00_005BCEC8(x1 - x0, y1 - y0));
}
