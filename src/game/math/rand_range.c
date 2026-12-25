/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00163408();

/* Returns a random float from min to max. */
f32 rand_range(f32 min, f32 max) {
    return min + ((f32) func_00163408() * (max - min) * 0.000030517578f);
}
