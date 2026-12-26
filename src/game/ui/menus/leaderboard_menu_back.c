/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_back(s32);
s32 gui_context_current();

/* Goes back to the previous menu page of the current player. */
void leaderboard_menu_back(void) {
    ui_menu_back(gui_context_current());
}
