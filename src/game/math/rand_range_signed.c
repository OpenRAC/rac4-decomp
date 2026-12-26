/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 rand_next_15_bits();

/* Returns a random float from min to max, negated half the time. */
f32 rand_range_signed(f32 min, f32 max) {
    f32 value;
    s32 random;

    random = rand_next_15_bits();
    value = min + ((f32) random * (max - min) * 0.000030517578f);
    if (random & 1) {
        value = -value;
    }
    return value;
}
