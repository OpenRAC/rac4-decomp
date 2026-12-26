#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Stores the old head word of record arg0 into its slot list, bumps the count, then calls `ui_player_set_mode` when arg1 differs. */
extern void ui_player_set_mode(s32 arg0, s32 arg1);
extern u8 ui_player_records_short[];

/* Changes a player's UI mode, first pushing the current one on the record's mode history. */
void ui_player_push_mode(s32 player, s32 mode) {
    s32 rec = player * 0x54;
    s32 old_mode = *(s32 *)(ui_player_records_short + rec);

    if (old_mode != mode) {
        *(s32 *)(ui_player_records_short + rec + *(s32 *)(ui_player_records_short + rec + 0x28) * 4 + 0x2C) = old_mode;
        *(s32 *)(ui_player_records_short + rec + 0x28) = *(s32 *)(ui_player_records_short + rec + 0x28) + 1;
        ui_player_set_mode(player, mode);
    }
}
