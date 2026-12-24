#include "vu0.h"

extern f32 func_00453B58(f32, f32);

/* The angle from position to target, turned the long way round when mode asks for the other direction. */
f32 func_00475C68(f32 target, f32 position, s32 mode) {
    f32 angle = func_00453B58(target, position);

    if (mode == 0 || angle * (f32)mode > 0.0f) {
        return angle;
    }
    if (fabs_asm(angle) <= 0.0017453292f) {
        return 0.0f;
    }
    if (angle > 0.0f) {
        return angle - 6.2831855f;
    }
    return angle + 6.2831855f;
}
