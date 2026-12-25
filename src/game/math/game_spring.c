#include "common.h"
/* Reference: OpenRAC/rac3-decomp src/levels/shared/L01_00448248.c, func_L01_004482A0. */
#include "vu0.h"
#include "names/game.h"

extern void math_spring_velocity(f32 *, f32, f32, f32, f32);

/* Springs *position toward target through *velocity and returns the distance left, snapping and
   stopping when within 1% of limit. */
f32 game_spring(f32 *position, f32 *velocity, f32 target, f32 acceleration, f32 damping, f32 limit) {
    f32 delta, sum;

    math_spring_velocity(velocity, target - *position, acceleration, damping, limit);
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
