#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 team_colors[];

/* Switches the moby to a mode: stores it, clears the mode timer, loads two parameters from the
   mode table and writes the mode into bits 11-14 of +0x36. Does nothing when already in that
   mode. */
void moby_set_mode(u8 *moby, s32 mode) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (*(s32 *)(vars + 0x54) != mode) {
        *(s32 *)(vars + 0x54) = mode;
        *(s32 *)(vars + 0x5C) = 0;
        *(s32 *)(vars + 0x64) = *(s32 *)(team_colors + (mode << 3));
        *(s32 *)(vars + 0x68) = *(s32 *)(team_colors + (mode << 3) + 4);
        *(u16 *)(moby + 0x36) = (*(u16 *)(moby + 0x36) & 0x87FF) | (mode << 11);
    }
}
