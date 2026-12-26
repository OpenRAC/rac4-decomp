/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Copies the menu's four option flags at 0x260 out to the destination array. */
void mp_four_toggle_screen_get_flags(s32 menu, s32 *dest) {
    s32 *src;
    s32 *out;
    s32 value;
    s32 count;

    out = dest;
    src = menu + 0x260;
    count = 3;
    do {
        value = *src;
        count -= 1;
        src += 1;
        *out = value;
        out += 1;
    } while (count >= 0);
}
