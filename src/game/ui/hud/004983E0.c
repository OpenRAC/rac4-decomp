#include "common.h"
#include "names/game_data.h"

extern s32 ui_menu_input_player;

/* Returns the player whose button the last menu input check used. */
s32 func_004983E0(void) {
    return ui_menu_input_player;
}
