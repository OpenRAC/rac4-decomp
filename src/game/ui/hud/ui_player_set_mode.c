#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_00437DC8(void);
extern void game_state_set_delay_frames(s32);
extern void game_state_request(s32, s32, s32, s32, s32);
extern void ui_player_store_mode(s32, s32);
extern s32 ui_player_get_mode(s32 arg0);
extern void ui_player_leave_mode(s32 index);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 D_0021EE18;
extern u8 ui_player_records_short[];

/* Sets the UI mode of a player (only player 0 unless the game mode is 1) and runs the handler
   for the new mode; does nothing when the record already holds it. Mode 2 also calls the
   `game_state_request` and `game_state_set_delay_frames` pair offline. */
void ui_player_set_mode(s32 player, s32 mode) {
    s32 index = ((is_online_game ^ 1) == 0) ? player : 0;
    s32 one = 1;

    if (*(s32 *)(ui_player_records_short + index * 0x54) == mode &&
        *(s32 *)(ui_player_records_short + index * 0x54 + 4) == mode) {
        return;
    }
    if (is_online_game == 0 && D_0021EDD8 == one) {
        if (mode == D_0021EDD8) {
            ui_player_store_mode(1, 1);
            ui_player_leave_mode(1);
        } else if (ui_player_get_mode(1) != 0) {
            ui_player_store_mode(1, 0);
            ui_player_leave_mode(1);
        }
    }
    if (D_0021EE18 == 0 && is_online_game != 1 && mode == 2) {
        game_state_request(3, 1, 1, 0, 0);
        game_state_set_delay_frames(func_00437DC8() != 0);
    }
    ui_player_store_mode(index, mode);
    ui_player_leave_mode(index);
}
