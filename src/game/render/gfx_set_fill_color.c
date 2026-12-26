#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s64 screen_copy_fill_color_short[];

/* Stores an opaque RGB color, with alpha 0x80, into a packet's color register. */
void gfx_set_fill_color(s32 red, s32 green, s32 blue) {
    screen_copy_fill_color_short[0] = red | ((s64)green << 8) | ((s64)blue << 16) | 0x80000000LL;
}
