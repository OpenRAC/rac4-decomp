/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00163408();

/* Returns a random integer below limit. */
s32 rand_below(s32 limit) {
    return func_00163408() % limit;
}
