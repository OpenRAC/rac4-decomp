#include "common.h"
#include "names/pal/game_data.h"
extern s32 is_online_game, D_0021EE58;
s32 ui_menu_input_player = 0;
extern s32 func_004990A0(s32, s32), func_00506BB8(void);
/* Returns the menu button code pressed, from the current player in game mode 1, else from player
   0 or, in split play, the second player, and records which one. */
s32 func_00499120(s32 mode)
{
    s32 result;
    if (is_online_game != 1) {
        ui_menu_input_player = 0;
        result = func_004990A0(0, mode);
        if (!is_online_game && D_0021EE58 == 1) {
            s32 other = func_004990A0(1, mode);
            if ((other && other < result) || !result) {
                result = other;
                ui_menu_input_player = 1;
            }
        }
    } else {
        ui_menu_input_player = func_00506BB8();
        result = func_004990A0(func_00506BB8(), mode);
    }
    return result;
}
