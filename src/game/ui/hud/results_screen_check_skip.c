#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_take_menu_button(s32);
extern s32 results_screen_state_short[];

/* Calls `ui_take_menu_button`(2); on result 1 or 0xD, raises `results_screen_state_short` to 8 and sets a flag word at offset 0x7C. */
void results_screen_check_skip(void) {
    s32 temp_v0;

    temp_v0 = ui_take_menu_button(2);
    if ((temp_v0 == 1) || (temp_v0 == 0xD)) {
        if (results_screen_state_short[0] < 8) {
            results_screen_state_short[31] = 1;
            results_screen_state_short[0] = 8;
        }
    }
}
