#include "common.h"
#include "names/game.h"

extern s64 D_20C428[];

/* Stores an opaque RGB color, with alpha 0x80, into a packet's color register. */
void gfx_set_fill_color(s32 red, s32 green, s32 blue) {
    D_20C428[0] = red | ((s64)green << 8) | ((s64)blue << 16) | 0x80000000LL;
}
