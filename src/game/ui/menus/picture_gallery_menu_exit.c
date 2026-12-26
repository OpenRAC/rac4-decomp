/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 pause_menu_request_open_sound();
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Sets a byte flag through `pause_menu_request_open_sound` and leaves the menus of the current player. */
void picture_gallery_menu_exit(void) {
    pause_menu_request_open_sound();
    ui_player_leave_menu(gui_context_current(), -1);
}
