/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 language_menu_set_language(s32);

/* Menu callback: plays sound 0x10 and applies setting value 2. */
void language_menu_choose_second(void) {
    ui_play_sound(0x10);
    language_menu_set_language(2);
}
