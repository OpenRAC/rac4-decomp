#include "game_mode_queries.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_player_try_equip_weapon(s32 a0, s32 a1);
extern s32 *weapon_current_slot(s32);
extern s32 quick_select_short[];

// Clear the word at 0x28 of record arg0 of `quick_select_short`; if it was the value `ui_player_get_equipped_weapon` returns, notify `ui_player_try_equip_weapon`.
void quick_select_clear_weapon_override(s32 arg0) {
    s32 temp_s0;
    s32 *rec;

    rec = (s32 *)((u8 *)quick_select_short + arg0 * 0xB8);
    temp_s0 = rec[10];
    rec[10] = 0;
    if (ui_player_get_equipped_weapon(arg0) == temp_s0) {
        ui_player_try_equip_weapon(arg0, *weapon_current_slot(arg0));
    }
}
