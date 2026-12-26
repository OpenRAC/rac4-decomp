#include "common.h"
#include "names/game.h"
#include "names/levels.h"

s32 *weapon_current_slot();                               /* extern */

/* Returns the word `weapon_current_slot` points to: the player's current weapon slot entry. */
s32 weapon_current_id_level(void) {
    return *weapon_current_slot();
}
