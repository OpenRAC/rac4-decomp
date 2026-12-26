/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 challenge_menu_start_selected();

/* Message box callback: on yes plays sound 14 and starts the selected challenge; on no plays
   sound 12. */
void challenge_menu_start_confirmed(s32 confirmed) {
    if (confirmed != 0) {
        ui_play_sound(0xE);
        challenge_menu_start_selected();
        return;
    }
    ui_play_sound(0xC);
}
