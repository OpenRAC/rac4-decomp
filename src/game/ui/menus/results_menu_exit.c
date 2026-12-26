/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 pause_menu_request_open_sound();
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();
extern s8 D_0021FC11_[];
#define D_0021FC11 (D_0021FC11_[0])

/* Clears a byte flag, sets another through `pause_menu_request_open_sound` and leaves the menus of the current
   player. */
void results_menu_exit(void) {
    D_0021FC11 = 0;
    pause_menu_request_open_sound();
    ui_player_leave_menu(gui_context_current(), -1);
}
