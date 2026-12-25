/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"

/* Returns how much of amount units are paid when cur have been earned already: full value up to step,
   then each further band is worth rate times the one before, and never less than limit. */
s32 reward_apply_falloff(s32 amount, f32 earned, f32 step, f32 rate, f32 limit) {
    f32 total = 0.0f;
    f32 threshold = step;
    f32 remaining = (f32)amount;
    f32 scale = 1.0f;
    f32 next;
    f32 part;

    while (remaining > 0.0f) {
        if (earned < threshold) {
            part = threshold - earned;
            part = part < remaining ? part : remaining;
            total += part;
            remaining -= part;
        }
        next = scale * rate;
        if (next < limit) {
            total += remaining / scale * limit;
            break;
        }
        scale = next;
        remaining *= rate;
        threshold += step * scale;
    }
    return (s32)total;
}
