/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 pause_menu_request_open_sound();
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Calls `pause_menu_request_open_sound`, then `ui_player_leave_menu` with the current GUI context and -1; probably closes
   the picture list screen. */
void picture_list_exit(void) {
    pause_menu_request_open_sound();
    ui_player_leave_menu(gui_context_current(), -1);
}
