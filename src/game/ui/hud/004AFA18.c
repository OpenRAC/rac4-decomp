/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Releases the object in slot 0x17 of the current gui page. */
void func_004AFA18(void) {
    gui_release_page_root(0x17);
}
