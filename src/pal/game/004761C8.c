/* PAL reference: OpenRAC/rac3-decomp src/levels/shared/L01_00448248.c, func_L01_004482A0. */
#include "vu0.h"

extern void func_00476020(f32 *, f32, f32, f32, f32);

f32 func_004761C8(f32 *position, f32 *velocity, f32 target, f32 acceleration, f32 damping, f32 limit) {
    f32 delta, sum;

    func_00476020(velocity, target - *position, acceleration, damping, limit);
    sum = *position + *velocity;
    *position = sum;
    delta = target - sum;
    if (fabs_asm(delta) < limit * 0.01f) {
        *position = target;
        *velocity = 0.0f;
        return *velocity;
    }
    return delta;
}
