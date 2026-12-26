/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Leaves the menus of the current player. */
void small_gallery_menu_exit(void) {
    ui_player_leave_menu(gui_context_current(), -1);
}
