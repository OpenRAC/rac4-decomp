#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void hud_multiplier_set();                                  /* extern */

/* Sets a player's HUD multiplier count through `hud_multiplier_set`. */
void hud_multiplier_set_level(void) {
    hud_multiplier_set();
}
