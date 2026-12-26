/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_players_init();

/* Calls `ui_players_init` and does nothing else. */
void ui_players_init_forward(void) {
    ui_players_init();
}
