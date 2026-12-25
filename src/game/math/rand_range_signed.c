/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00163408();

/* Returns a random float from min to max, negated half the time. */
f32 rand_range_signed(f32 min, f32 max) {
    f32 value;
    s32 random;

    random = func_00163408();
    value = min + ((f32) random * (max - min) * 0.000030517578f);
    if (random & 1) {
        value = -value;
    }
    return value;
}
