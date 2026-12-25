/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00163408();

/* Returns a random integer from min to max inclusive. */
s32 rand_int(s32 min, s32 max) {
    return (func_00163408() % (s32) ((max - min) + 1)) + min;
}
