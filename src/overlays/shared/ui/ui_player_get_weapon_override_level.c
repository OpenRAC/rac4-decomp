#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_player_get_weapon_override();                                  /* extern */

/* Forwards its arguments to `ui_player_get_weapon_override` and does nothing else. */
void ui_player_get_weapon_override_level(void) {
    ui_player_get_weapon_override();
}
