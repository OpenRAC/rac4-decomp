#include "common.h"
#include "names/game.h"
#include "names/levels.h"

s32 ui_player_get_mode();                                  /* extern */

/* Calls `ui_player_get_mode`, which gives a player's current UI mode; arguments are passed along
   unchanged. */
s32 ui_player_get_mode_level(void) {
    return ui_player_get_mode();
}
