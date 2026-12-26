#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern s32 is_online_game, D_0021EE58;
s32 ui_menu_input_player = 0;
extern s32 ui_player_take_menu_button(s32, s32), gui_context_current_pal(void);
/* Returns the menu button code pressed, from the current player in game mode 1, else from player
   0 or, in split play, the second player, and records which one. */
s32 ui_take_menu_button(s32 mode)
{
    s32 result;
    if (is_online_game != 1) {
        ui_menu_input_player = 0;
        result = ui_player_take_menu_button(0, mode);
        if (!is_online_game && D_0021EE58 == 1) {
            s32 other = ui_player_take_menu_button(1, mode);
            if ((other && other < result) || !result) {
                result = other;
                ui_menu_input_player = 1;
            }
        }
    } else {
        ui_menu_input_player = gui_context_current_pal();
        result = ui_player_take_menu_button(gui_context_current_pal(), mode);
    }
    return result;
}
