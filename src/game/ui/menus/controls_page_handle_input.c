/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_take_menu_button(s32);
s32 ui_menu_back(s32);
s32 gui_context_current();

/* Goes back in the menu when menu input 6 returns 1 or 13. */
void controls_page_handle_input(void) {
    s32 input;

    input = ui_take_menu_button(6);
    if ((input == 1) || (input == 0xD)) {
        ui_menu_back(gui_context_current());
    }
}
