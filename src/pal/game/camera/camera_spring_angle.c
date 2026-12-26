/* cflags: -ffast-math */
#include "vu0.h"
#include "names/pal/game.h"

extern f32 angle_sub_pal(f32 target, f32 current);
extern f32 angle_add_pal(f32 angle, f32 step);

static inline f32 clampVelocity(f32 value, f32 limit)
{
    value = value > limit ? limit : value;
    return value < -limit ? -limit : value;
}

/* A zero speed limit disables only the first clamp. The remaining
 * angular distance always limits the final step. */
f32 camera_spring_angle(f32 *velocity, f32 current, f32 target, f32 acceleration, f32 damping, f32 limit)
{
    f32 difference = angle_sub_pal(target, current);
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
    return angle_add_pal(current, step);
}
