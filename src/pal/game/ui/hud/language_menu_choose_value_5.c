#include "common.h"
#include "names/pal/game.h"

extern void ui_play_sound(s32);
extern void language_menu_set_language(s32);

// Calls `ui_play_sound`(16), then opens the five-entry menu `language_menu_set_language` with 5.
void language_menu_choose_value_5(void) {
    ui_play_sound(0x10);
    language_menu_set_language(5);
}
