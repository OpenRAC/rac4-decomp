/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Stores one value in the four words ending at byte offset 0x4C, probably the four vertex colors
   of a quad. */
void quad_set_color(s32 quad, s32 color) {
    u32 slot;
    s32 i;

    slot = (u32)(quad + 0x4C);
    i = 3;
    do {
        *(s32 *)slot = color;
        i -= 1;
        slot -= 4;
    } while (i >= 0);
}
