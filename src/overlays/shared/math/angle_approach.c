/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 angle_sub(f32 to, f32 from);
extern f32 angle_add(f32 angle, f32 delta);

/* Turns an angle towards a target by at most `step`, without overshooting, and returns the new
   angle. */
f32 angle_approach(f32 current, f32 target, f32 step)
{
    f32 difference = angle_sub(target, current);
    f32 amount;
    f32 limit;

    if (difference > 0.0f)
        amount = step;
    else
        amount = -step;
    limit = __builtin_fabsf(difference);
    amount = amount > limit ? limit : amount;
    amount = amount < -limit ? -limit : amount;
    return angle_add(current, amount);
}
