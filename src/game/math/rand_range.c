/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 rand_next_15_bits();

/* Returns a random float from min to max. */
f32 rand_range(f32 min, f32 max) {
    return min + ((f32) rand_next_15_bits() * (max - min) * 0.000030517578f);
}
