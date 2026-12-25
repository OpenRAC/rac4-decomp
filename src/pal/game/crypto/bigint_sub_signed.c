/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

extern s32 bigint_compare(s32, s32);
extern s32 bigint_sub(s32, s32, s32);

/* Stores the difference of two numbers without its sign, and the sign as 1 or -1. */
s32 func_004123E8__pal(s32 a, s32 b, s32 *sign, s32 result) {
    if (bigint_compare(a, b) >= 0) {
        *sign = 1;
        return bigint_sub(a, b, result);
    }
    *sign = -1;
    return bigint_sub(b, a, result);
}
