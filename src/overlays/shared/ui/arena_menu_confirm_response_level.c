#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_play_sound();                                 /* extern */
void arena_menu_accept();                                  /* extern */

/* Answers the arena menu's prompt: with a nonzero argument probably plays menu sound 0xE and
   accepts, otherwise plays sound 0xC. */
void arena_menu_confirm_response_level(s32 confirmed) {
    if (confirmed != 0) {
        ui_play_sound(0xE);
        arena_menu_accept();
        return;
    }
    ui_play_sound(0xC);
}
