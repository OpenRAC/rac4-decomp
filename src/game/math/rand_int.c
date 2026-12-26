/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 rand_next_15_bits();

/* Returns a random integer from min to max inclusive. */
s32 rand_int(s32 min, s32 max) {
    return (rand_next_15_bits() % (s32) ((max - min) + 1)) + min;
}
