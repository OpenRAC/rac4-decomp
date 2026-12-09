/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L02_0030FB58. */
#include "common.h"

f32 func_L02_003C5B40(f32 angle)
{
    const f32 pi = 3.1415927f;
    const f32 turn = 6.2831855f;

    if (angle < 0.0f) {
        angle = pi - angle;
        angle -= (f32)(s32)(angle / turn) * turn;
        return pi - angle;
    }
    angle += pi;
    angle -= (f32)(s32)(angle / turn) * turn;
    return angle - pi;
}
