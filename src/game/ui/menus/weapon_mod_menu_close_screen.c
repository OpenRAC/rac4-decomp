/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_back(s32);
s32 gui_context_current();

/* Calls `ui_menu_back` for the current context, which probably closes the menu screen. */
void weapon_mod_menu_close_screen(void) {
    ui_menu_back(gui_context_current());
}
