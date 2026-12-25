/* cflags: -mno-split-addresses */
#include "common.h"

/* Copies four words from the source array into the menu's four option flags at 0x260. */
void func_L00_007629E0(s32 menu, s32 *source) {
    s32 *dest;
    s32 *src;
    s32 value;
    s32 count;

    src = source;
    dest = menu + 0x260;
    count = 3;
    do {
        value = *src;
        count -= 1;
        src += 1;
        *dest = value;
        dest += 1;
    } while (count >= 0);
}
