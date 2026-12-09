#include "common.h"

#include "vu0.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L00_005F53C8(u8 *, vu0_q, s32, f32, f32);

/* Pass fparg0 and the result for (arg2 - vector at arg0+0x10).xy to func_L00_005F53C8. */
void func_L01_005AB2A0(u8 *arg0, vu0_q arg1, vu0_q arg2, f32 fparg0) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);
    func_L00_005F53C8(arg0, arg1, 0, fparg0,
                      func_L00_005BCEC8(vec_x(arg2) - vec_x(v), vec_y(arg2) - vec_y(v)));
}
