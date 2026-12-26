#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_player_records_short[];

/* Returns the byte at 0x1C of a player's UI record. */
u8 ui_player_get_weapon_override(s32 player) {
    u8 *record = &ui_player_records_short[player * 0x54];
    return record[0x1C];
}
