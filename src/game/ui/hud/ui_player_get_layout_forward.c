/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_player_get_layout();

/* Calls `ui_player_get_layout` and does nothing else. */
void ui_player_get_layout_forward(void) {
    ui_player_get_layout();
}
