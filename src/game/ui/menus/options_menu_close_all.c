/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 pause_menu_request_open_sound();
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Calls `pause_menu_request_open_sound` and closes the current player's menu stack. */
void options_menu_close_all(void) {
    pause_menu_request_open_sound();
    ui_player_leave_menu(gui_context_current(), -1);
}
