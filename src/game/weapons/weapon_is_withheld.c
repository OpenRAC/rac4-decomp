#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 player_progress[];

/* Tells whether the weapon is one of the four in the withheld list. */
s32 weapon_is_withheld(void *unused, s32 weapon_id)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (player_progress[0x29 + i] != 0 && player_progress[0x29 + i] == weapon_id) {
            return 1;
        }
    }
    return 0;
}
