/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 snd_dispatch_callbacks();
s32 ui_menu_push_page(s32, s32);
s32 title_set_two_player_choice(s32);
s32 sound_update();
s32 sound_play_by_index(s32, s32, s32);

/* Runs a command through `sound_play_by_index`, waits until `snd_dispatch_callbacks` returns zero, clears the flag
   read by `title_get_two_player_choice` and switches to entry 0x21. */
void title_menu_choose_first(void) {
    sound_play_by_index(0xB, 0, 0);
    sound_update();
    do {

    } while (snd_dispatch_callbacks() != 0);
    title_set_two_player_choice(0);
    ui_menu_push_page(0, 0x21);
}
