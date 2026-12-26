/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern s32 *weapon_current_slot(s32);

/* Returns the player's current weapon id. */
s32 weapon_get_current(s32 player) {
    return *weapon_current_slot(player);
}
