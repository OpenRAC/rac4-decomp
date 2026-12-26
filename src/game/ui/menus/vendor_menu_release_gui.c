/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Calls `gui_release_page_root` with slot 0xF, the slot the shop screen was registered in. */
void vendor_menu_release_gui(void) {
    gui_release_page_root(0xF);
}
