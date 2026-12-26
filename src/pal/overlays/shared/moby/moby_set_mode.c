#include "common.h"
#include "pal/table_003982C8.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

/* Switches the moby to a mode: stores it, clears the mode timer, loads two parameters from the
   mode table and writes the mode into bits 11-14 of +0x36. Does nothing when already in that
   mode. */
void moby_set_mode(void *moby, s32 mode)
{
    u32 index;
    u8 *state = *(u8 **)((u8 *)moby + 0xAC);
    if (*(s32 *)(state + 0x54) != mode) {
        *(s32 *)(state + 0x54) = mode;
        *(s32 *)(state + 0x5C) = 0;
        index = (u32)mode;
        *(s32 *)(state + 0x64) = team_colors[index].a;
        *(s32 *)(state + 0x68) = team_colors[index].b;
        *(u16 *)((u8 *)moby + 0x36) = (u16)((*(u16 *)((u8 *)moby + 0x36) & 0x87FF) | ((u32)mode << 11));
    }
}
