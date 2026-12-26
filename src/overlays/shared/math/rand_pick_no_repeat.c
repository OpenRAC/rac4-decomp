/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60D0(s32, s32);

/* Picks a random one of the variadic s32 values, retrying while it equals *last_pick; stores and returns it. */
s32 rand_pick_no_repeat(s32 *last_pick, s32 count, ...)
{
    s32 buf[32];
    char *ap;
    s32 i;
    s32 j;
    s32 pick;

    ap = (char *)__builtin_next_arg(count)
       - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    i = 0;
    do {
        buf[i] = *(s32 *)((ap += 8) - 8);
        i++;
    } while (i < count);

    j = 15;
    do {
        pick = buf[func_L00_005E60D0(0, count - 1)];
        j--;
    } while (j != -1 && pick == *last_pick);
    *last_pick = pick;
    return pick;
}
