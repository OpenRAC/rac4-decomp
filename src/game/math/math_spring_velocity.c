/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

static inline f32 clampVelocity(f32 value, f32 lower, f32 upper)
{
    value = upper < value ? upper : value;
    return lower > value ? lower : value;
}

/* Accelerate toward the target and damp the current velocity.
 * A positive limit caps the step. Never step farther than the remaining delta. */
void math_spring_velocity(f32 *velocity, f32 delta, f32 acceleration, f32 damping, f32 limit)
{
    f32 bound = fabs_asm(delta);
    f32 lower = -bound;
    f32 next = clampVelocity(*velocity, lower, bound);

    next += acceleration * delta - damping * next;
    *velocity = next;
    if (limit > 0.0f) {
        *velocity = clampVelocity(*velocity, -limit, limit);
    }
    *velocity = clampVelocity(*velocity, lower, bound);
}
