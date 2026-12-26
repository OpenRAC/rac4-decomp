/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s16 pending_level_up_weapons[];

/* Removes value from the pending weapon set; returns whether it was there. */
s32 weapon_pending_level_up_remove(s32 weapon)
{
    s32 i = 0;
    s16 *p;

    p = pending_level_up_weapons;
    for (; i < 8; i++, p++) {
        if (*p == weapon) {
            *p = 0;
            return 1;
        }
    }
    return 0;
}
