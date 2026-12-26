#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_player_get_layout();                                  /* extern */

/* Forwards its arguments to `ui_player_get_layout` and does nothing else. */
void ui_player_get_layout_level(void) {
    ui_player_get_layout();
}
