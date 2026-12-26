#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void weapon_set_current();                                  /* extern */

/* Makes a weapon the player's current one by passing its arguments on to `weapon_set_current`. */
void weapon_set_current_level(void) {
    weapon_set_current();
}
