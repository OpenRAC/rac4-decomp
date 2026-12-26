#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 game_state;
extern s32 ui_player_can_use_menu(s32, s32);

/* Returns 1 when `game_state` is 0 and the player may use the menu, else 0. */
s64 ui_player_can_pause(s32 player) {
    s64 value0;
    s32 value1;
    s32 value2;
    s32 value3;

    value1 = game_state;
    value0 = 0;
    if (value1 == 0) {
        value2 = ui_player_can_use_menu(player, 0);
        value3 = ((u32)(0) < (u32)(value2));
        value0 = value3;
    }
    return value0;
}
