#include "common.h"
#include "names/game.h"

void ui_play_sound();                                 /* extern */
void language_menu_set_language();                                 /* extern */

/* Menu callback: plays sound 0x10 and applies setting value 4. */
void language_menu_choose_third(void) {
    ui_play_sound(0x10);
    language_menu_set_language(4);
}
