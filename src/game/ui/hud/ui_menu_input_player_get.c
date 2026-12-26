#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_menu_input_player;

/* Returns the player whose button the last menu input check used. */
s32 ui_menu_input_player_get(void) {
    return ui_menu_input_player;
}
