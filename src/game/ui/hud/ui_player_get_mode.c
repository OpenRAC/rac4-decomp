#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_player_records_short[];

/* Returns the current UI mode of a player. */
s32 ui_player_get_mode(s32 player) {
    return *(s32 *)((char *)ui_player_records_short + (player * 0x54));
}
