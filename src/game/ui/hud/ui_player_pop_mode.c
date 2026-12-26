#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { char _p0[0x28]; s32 n; s32 mode_history[10]; } UiPlayerRecord;
extern UiPlayerRecord ui_player_records[];
void ui_player_set_mode(s32, s32);
/* Returns a player to the previous UI mode in the history, if any. */
void ui_player_pop_mode(s32 player) {
    if (ui_player_records[player].n > 0) {
        ui_player_records[player].n--;
        ui_player_set_mode(player, ui_player_records[player].mode_history[ui_player_records[player].n]);
    }
}
