/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Removes the five widget groups from the page. */
void ui_widgets_destroy(void) {
    gui_release_page_root(0x15);
    gui_release_page_root(0xE);
    gui_release_page_root(0x13);
    gui_release_page_root(0x14);
    gui_release_page_root(0x12);
}
