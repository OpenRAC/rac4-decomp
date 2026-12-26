/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Calls `gui_release_page_root` with slot 0xF, the slot the menu's screen was registered in. */
void weapon_mod_menu_release_gui(void) {
    gui_release_page_root(0xF);
}
