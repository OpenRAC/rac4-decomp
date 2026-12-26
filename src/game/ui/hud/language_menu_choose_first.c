/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 language_menu_set_language(s32);

/* Menu callback: plays sound 0x10 and applies setting value 0. */
void language_menu_choose_first(void) {
    ui_play_sound(0x10);
    language_menu_set_language(0);
}
