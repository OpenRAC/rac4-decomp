#include "common.h"
#include "names/game.h"

/* Fills a text window: its edges, anchor point, line height and flags. The measured size and the
   offsets are cleared. */
void font_set_window(void *window, s16 top, s16 bottom, s16 left, s16 right, s16 x, s16 y, s16 line_height, s32 flags) {
    *(s16 *)(window + 0x00) = top;
    *(s16 *)(window + 0x02) = bottom;
    *(s16 *)(window + 0x04) = left;
    *(s16 *)(window + 0x06) = right;
    *(s16 *)(window + 0x08) = x;
    *(s16 *)(window + 0x0A) = y;
    *(s16 *)(window + 0x0C) = 0;
    *(s16 *)(window + 0x0E) = 0;
    *(s16 *)(window + 0x10) = line_height;
    *(s16 *)(window + 0x12) = (s16) flags;
    *(s16 *)(window + 0x14) = 0;
    *(s16 *)(window + 0x16) = 0;
}
