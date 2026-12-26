/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Removes the page held in slot 15 of the active object. */
void controls_page_release(void) {
    gui_release_page_root(0xF);
}
