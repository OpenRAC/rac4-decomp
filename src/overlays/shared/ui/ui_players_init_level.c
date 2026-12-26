#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_players_init();                                  /* extern */

/* Resets the UI state of all four players through `ui_players_init`. */
void ui_players_init_level(void) {
    ui_players_init();
}
