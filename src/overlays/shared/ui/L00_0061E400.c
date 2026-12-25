#include "common.h"
#include "names/game.h"

void ui_players_init();                                  /* extern */

/* Resets the UI state of all four players through `ui_players_init`. */
void func_L00_0061E400(void) {
    ui_players_init();
}
