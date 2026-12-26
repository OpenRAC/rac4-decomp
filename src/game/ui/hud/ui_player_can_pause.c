#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 game_state;

s32 ui_player_can_use_menu(s32, s32);

/* Returns 1 when `game_state` is 0 and the player may use the menu, else 0. */
s64 ui_player_can_pause(s32 player) {
    s64 ret = 0;
    s32 t;

    if (game_state == 0) {
        ret = (t = ui_player_can_use_menu(player, 0) != 0);
    }
    return ret;
}
