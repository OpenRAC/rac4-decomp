/* cflags: @divpad */
#include "common.h"

/* Decides whether an animation whose speed is `speed` suits `wanted` better than one whose speed
   is `best_speed`: for a value of 0 or less only a non-moving one beats a moving one, else the closer
   of the two wins. */
s32 func_00487F08(f32 wanted, f32 best_speed, f32 speed)
{
    s32 result;

    if (wanted <= 0.0f) {
        result = 0;
        if (!(speed <= 0.0f && best_speed > 0.0f)) {
            goto done;
        }
        return 1;
    }
    result = 0;
    if (speed > 0.0f) {
        if (best_speed <= 0.0f) {
            return 1;
        }
        result = 1;
        if (!(((wanted - speed) / (best_speed - speed)) < 0.5f)) {
            result = 0;
        }
    }
done:
    return result;
}
