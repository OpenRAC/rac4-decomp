#include "common.h"
#include "names/game.h"
#include "names/levels.h"

u8 ui_player_get_weapon_override();                                  /* extern */

/* Forwards its arguments to `ui_player_get_weapon_override` and returns its result. */
u8 ui_player_get_weapon_override_level(void) {
    return ui_player_get_weapon_override();
}
