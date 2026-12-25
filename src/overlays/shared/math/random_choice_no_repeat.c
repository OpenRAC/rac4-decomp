#include "common.h"
#include "names/levels.h"

extern u8 func_L00_005E60D0(s32, s32);

/* Picks one of the `n` variadic values at random, never the same position as last time, and
   returns it. The last position is kept in the byte at the first argument. */
s32 random_choice_no_repeat(u8 *last_index, s32 n, ...) {
    char *args;
    s32 index;
    s32 value;

    index = func_L00_005E60D0(0, n - 1);
    if (index == *last_index) {
        index = (index + 1) % n;
    }
    *last_index = index;
    args = (char *)__builtin_next_arg(n) - (8 - __builtin_args_info(2)) * 8;
    do {
        args += 8;
        value = *(s32 *)(args - 8);
        index--;
    } while (index != -1);
    return value;
}
