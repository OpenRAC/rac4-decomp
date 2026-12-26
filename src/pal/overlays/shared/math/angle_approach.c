/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"

extern f32 angle_sub_pal(f32 to, f32 from);
extern f32 angle_add_pal(f32 angle, f32 delta);

/* Move toward the target angle without overshooting. */
f32 angle_approach(f32 current, f32 target, f32 step)
{
    f32 difference = angle_sub_pal(target, current);
    f32 amount;
    f32 limit;

    if (difference > 0.0f)
        amount = step;
    else
        amount = -step;
    limit = __builtin_fabsf(difference);
    amount = amount > limit ? limit : amount;
    amount = amount < -limit ? -limit : amount;
    return angle_add_pal(current, amount);
}
