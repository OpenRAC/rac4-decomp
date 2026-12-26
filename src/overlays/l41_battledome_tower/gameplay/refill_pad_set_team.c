#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
/* Donor: src/overlays/shared/moby/moby_set_mode.c at 968f5f84. */

extern u8 team_colors[];

/* Gives a refill pad a new team: stores it, clears the last use time, copies the team's two
   colors and puts the team in the moby's color bits. */
void refill_pad_set_team(u8 *moby, s32 team) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (*(s32 *)(vars + 0x54) != team) {
        *(s32 *)(vars + 0x54) = team;
        *(s32 *)(vars + 0x5C) = 0;
        *(s32 *)(vars + 0x64) = *(s32 *)(team_colors + (team << 3));
        *(s32 *)(vars + 0x68) = *(s32 *)(team_colors + (team << 3) + 4);
        *(u16 *)(moby + 0x36) = (*(u16 *)(moby + 0x36) & 0x87FF) | (team << 11);
    }
}
