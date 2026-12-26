/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_player_get_mode();

/* Calls `ui_player_get_mode` and returns its result. */
s32 ui_player_get_mode_forward(void) {
    return ui_player_get_mode();
}
