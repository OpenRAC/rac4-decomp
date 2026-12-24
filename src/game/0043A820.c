/* cflags: -ffast-math */
#include "vu0.h"

extern f32 func_00453B58(f32 target, f32 current);
extern f32 func_00453B10(f32 angle, f32 step);

static inline f32 clampVelocity(f32 value, f32 limit)
{
    value = value > limit ? limit : value;
    return value < -limit ? -limit : value;
}

/* A zero speed limit disables only the first clamp. The remaining
 * angular distance always limits the final step. */
f32 func_0043A820(f32 *velocity, f32 current, f32 target, f32 acceleration, f32 damping, f32 limit)
{
    f32 difference = func_00453B58(target, current);
    f32 previous = *velocity;
    f32 speed;
    f32 step;
    f32 remaining;

    speed = previous + (acceleration * difference - damping * previous);
    *velocity = speed;
    if (limit != 0.0f)
        *velocity = clampVelocity(speed, limit);

    remaining = fabs_asm(difference);
    step = clampVelocity(*velocity, remaining);
    *velocity = step;
    return func_00453B10(current, step);
}
