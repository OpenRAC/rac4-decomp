#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_player_set_mode();                                  /* extern */

/* Sets a player's UI mode by passing its arguments on to `ui_player_set_mode`. */
void ui_player_set_mode_level(void) {
    ui_player_set_mode();
}
