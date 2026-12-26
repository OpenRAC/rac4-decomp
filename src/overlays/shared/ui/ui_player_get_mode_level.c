#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_player_get_mode();                                  /* extern */

/* Calls `ui_player_get_mode`, which gives a player's current UI mode; arguments are passed along
   unchanged. */
void ui_player_get_mode_level(void) {
    ui_player_get_mode();
}
