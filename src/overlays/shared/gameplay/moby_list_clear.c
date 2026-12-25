/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Empties a moby list: zeroes its 16 entries and the count. Returns 1. */
s32 moby_list_clear(void *list) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 0xF;
    var_v0 = (s32 *)((u32)list + 0x3C);
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
    *(s32 *)((u32)list + 0x40) = 0;
    return 1;
}
