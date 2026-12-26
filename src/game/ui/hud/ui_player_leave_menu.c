#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_player_pad_is_ready(s32);
extern void ui_play_sound(s32);
extern void ui_player_pop_mode(s32);
extern void pause_menu_request_open_sound(void);

extern s32 is_online_game;
extern s32 D_0021EDD8;

/* Dispatcher with conditional cleanup. */
void ui_player_leave_menu(s32 arg0, s32 arg1) {
    if (ui_player_pad_is_ready(arg0) != 0) {
        if ((is_online_game == 0) && (D_0021EDD8 == 1)) {
            if (ui_player_pad_is_ready(arg0 == 0) == 0) {
                return;
            }
        }
        pause_menu_request_open_sound();
        if (arg1 != -1) {
            ui_play_sound(arg1);
        }
        ui_player_pop_mode(arg0);
    }
}
