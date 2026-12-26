#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 item_select_is_available();
extern s32 is_online_game;
extern s32 D_0021EDD8;

// Call `item_select_is_available` unless the two flags are in their default state and arg0 is below 4.
s32 item_select_is_slot_selectable(s32 arg0) {
    if (is_online_game == 0 && D_0021EDD8 == 1 && arg0 < 4) {
        return 0;
    }
    return item_select_is_available();
}
