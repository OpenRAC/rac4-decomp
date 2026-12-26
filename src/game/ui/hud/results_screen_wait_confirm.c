#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Clears byte 0x160 of `results_screen_state_short`, calls `ui_play_sound`(0xE), then sets the word at offset 0 to its value plus one, or to 0xD when the word at offset 8 is zero. */
extern s32 ui_take_menu_button(s32);
extern void ui_play_sound(s32 arg0);
extern u8 results_screen_state_short[];

/* On the confirm button, plays a sound and advances, skipping to step 13 when there are no
   results to leave from. */
void results_screen_wait_confirm(void) {
    u8 *temp_s0;
    s32 var_v0;

    if (ui_take_menu_button(2) == 1) {
        temp_s0 = results_screen_state_short;
        temp_s0[0x160] = 0;
        ui_play_sound(0xE);
        if (*(s32 *)(temp_s0 + 8) != 0) {
            var_v0 = *(s32 *)results_screen_state_short + 1;
        } else {
            var_v0 = 0xD;
        }
        *(s32 *)results_screen_state_short = var_v0;
    }
}
