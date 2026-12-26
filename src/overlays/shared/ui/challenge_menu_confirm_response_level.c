#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_play_sound();                                 /* extern */
void challenge_menu_start_selected();                                  /* extern */

/* Answers a challenge prompt: with a nonzero argument probably plays menu sound 0xE and starts
   the selected challenge, otherwise plays sound 0xC. */
void challenge_menu_confirm_response_level(s32 confirmed) {
    if (confirmed != 0) {
        ui_play_sound(0xE);
        challenge_menu_start_selected();
        return;
    }
    ui_play_sound(0xC);
}
