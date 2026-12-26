/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Calls `gui_release_page_root` with 0x11; used by the difficulty select screen. */
void difficulty_menu_release(void) {
    gui_release_page_root(0x11);
}
