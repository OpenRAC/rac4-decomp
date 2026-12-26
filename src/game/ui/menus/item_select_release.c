/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Calls `gui_release_page_root` with 0xF; used by the item select screen. */
void item_select_release(void) {
    gui_release_page_root(0xF);
}
