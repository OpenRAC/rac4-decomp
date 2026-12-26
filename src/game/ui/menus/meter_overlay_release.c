/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Releases the object in slot 10 of the current gui page. */
void meter_overlay_release(void) {
    gui_release_page_root(0xA);
}
