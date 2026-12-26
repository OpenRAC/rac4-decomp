#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 lerp_float(f32, f32, f32);


/* Reads a repeating curve of period entries at position (1.0 is one cycle): calls sample with
   period times the current and the next index and blends the two results with a quadratic ease
   in and out. */
f32 cyclic_curve_sample(s32 unused, f32 position, s32 period, f32 (*sample)(s32)) {
    f32 scaled = position * period;
    s32 index = (s32)scaled;
    f32 blend = scaled - index;
    s32 next;
    s32 reduced = (index %= period);

    f32 first, second;

    if (position < 0.0f) {
        s32 last = period - 1;
        index = (index + last + period) % period;
        blend += 1.0f;
    }
    next = (index + 1) % period;

    if (blend < 0.5f) {
        f32 lower = blend + blend;
        blend = lower * lower * 0.5f;
    } else {
        f32 upper = blend - 0.5f;
        f32 one = 1.0f;
        upper = upper + upper;
        upper = one - upper;
        blend = one - upper * upper * 0.5f;
    }

    first = sample(period * index);
    second = sample(period * next);
    return lerp_float(first, second, blend);
}
