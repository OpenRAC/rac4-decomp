/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 arena_menu_accept();

/* Message box callback: accepting plays sound 14 and starts the challenge, rejecting plays sound
   12. */
void arena_menu_prompt_callback(void *accepted) {
    if (accepted != NULL) {
        ui_play_sound(0xE);
        arena_menu_accept();
        return;
    }
    ui_play_sound(0xC);
}
