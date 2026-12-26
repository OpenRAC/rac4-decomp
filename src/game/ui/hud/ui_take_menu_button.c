#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_player_take_menu_button(s32, s32);
extern s32 gui_context_current(void);
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 ui_menu_input_player = 0;

/* Returns the menu button code pressed, from the current player in game mode 1, else from player
   0 or, in split play, the second player, and records which one. */
s32 ui_take_menu_button(s32 owner) {
    s32 button;
    s32 other_button;

    if (is_online_game != 1) {
        ui_menu_input_player = 0;
        button = ui_player_take_menu_button(0, owner);
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            other_button = ui_player_take_menu_button(1, owner);
            if ((other_button != 0 && other_button < button) || button == 0) {
                ui_menu_input_player = 1;
                button = other_button;
            }
        }
    } else {
        ui_menu_input_player = gui_context_current();
        button = ui_player_take_menu_button(gui_context_current(), owner);
    }
    return button;
}
