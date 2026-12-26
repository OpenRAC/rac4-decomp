/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s16 pending_level_up_weapons[];

/* Insert a new value into an empty slot unless it is already present. */
s32 weapon_pending_level_up_add(s32 weapon)
{
    s32 index;
    for (index = 0; index < 8; index++) {
        if (!pending_level_up_weapons[index]) {
            pending_level_up_weapons[index] = weapon;
            return 1;
        }
        if (pending_level_up_weapons[index] == weapon)
            return 0;
    }
    return 0;
}
