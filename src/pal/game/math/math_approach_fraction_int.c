/* cflags: -fno-schedule-insns2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

/* Moves *value toward target by (target - *value) * rate, at least min_step, snapping when |rate| >= 1 or the gap is under min_step; returns the step. */
s32 math_approach_fraction_int(f32 rate, s32 *value, s32 target, s32 min_step)
{
    s32 cur;
    s32 step;

    cur = *value;
    step = target - cur;
    if (__builtin_fabsf(rate) >= 1.0f || abs_asm(step) < min_step) {
        *value = target;
    } else {
        step = (f32)step * rate;
        if (abs_asm(step) < min_step) {
            step = (cur < target) ? min_step : -min_step;
        }
        *value = cur + step;
    }
    return step;
}
