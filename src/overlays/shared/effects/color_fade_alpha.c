/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Lowers the top byte (alpha) of a color word by the amount, stopping at 0, and returns 1 once
   it is 0. */
s32 color_fade_alpha(s32 *color, s32 amount) {
    s32 value;
    s32 alpha;
    s32 lowered;

    value = *color;
    lowered = (value >> 0x18) - amount;
    alpha = (lowered <= -1) ? 0 : lowered;
    *color = (value & 0xFFFFFF) | (alpha << 0x18);
    return alpha == 0;
}
