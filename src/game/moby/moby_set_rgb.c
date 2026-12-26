#include "common.h"
#include "names/game.h"

// Packs three byte arguments into a word at offset 0x3C of moby.
void moby_set_rgb(void *moby, s32 red, s32 green, s32 blue) {
    *(s32 *)((u8 *)moby + 0x3C) = red | (green << 8) | (blue << 0x10);
}
