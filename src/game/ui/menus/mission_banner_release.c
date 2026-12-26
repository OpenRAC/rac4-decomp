/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Releases the object in slot 0xD of the current gui page. */
void mission_banner_release(void) {
    gui_release_page_root(0xD);
}
