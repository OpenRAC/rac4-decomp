#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Stores arg1 at byte 0x1C of entry arg0 of `ui_player_records_short` (0x54 bytes each) and calls `quick_select_set_weapon_override` and func_004C5658 when it changes. */
extern void quick_select_set_weapon_override(s32 arg0, s32 arg1);
extern void func_004C5658();
extern u8 ui_player_records_short[];

/* Stores a byte at 0x1C of a player's UI record and, when it changes, calls `quick_select_set_weapon_override` and
   func_004C5658. */
void ui_player_set_weapon_override(s32 player, s32 value) {
    u8 *record;

    record = &ui_player_records_short[player * 0x54];
    if (record[0x1C] != value) {
        record[0x1C] = value;
        quick_select_set_weapon_override(player, value);
        func_004C5658(player, value);
    }
}
