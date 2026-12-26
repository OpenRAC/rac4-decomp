/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_player_widgets_create();

/* Creates the current player's widgets through `ui_player_widgets_create`. */
void ui_player_widgets_create_forward(void) {
    ui_player_widgets_create();
}
