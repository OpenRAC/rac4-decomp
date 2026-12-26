/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Releases the object in slot 15 of the current menu page. */
void skin_menu_release(void) {
    gui_release_page_root(0xF);
}
