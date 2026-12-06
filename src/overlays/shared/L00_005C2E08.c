#include "common.h"
#include "vu0.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern f32 func_L00_005BD030(f32, f32);

/* Check whether the scaled angular alignment between +0x8C+0x10 and +0x30 is positive. */
s32 func_L00_005C2E08(u8 *arg0, f32 arg1) {
    u8 *p = *(u8 **)(arg0 + 0x8C);

    if (p != 0) {
        vu0_q a = *(vu0_q *)(p + 0x10);
        vu0_q b = *(vu0_q *)(arg0 + 0x30);
        return (arg1 * func_L00_005BD030(func_L00_005BCEC8(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b)),
                                         *(f32 *)(arg0 + 0x40))) > 0.0f;
    }
    return 0;
}
