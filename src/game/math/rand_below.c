/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 rand_next_15_bits();

/* Returns a random integer below limit. */
s32 rand_below(s32 limit) {
    return rand_next_15_bits() % limit;
}
