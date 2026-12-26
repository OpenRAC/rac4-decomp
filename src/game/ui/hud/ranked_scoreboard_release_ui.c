/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Releases the object in slot 5 of the current gui page. */
void ranked_scoreboard_release_ui(void) {
    gui_release_page_root(5);
}
