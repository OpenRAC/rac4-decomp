/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00498CF8();
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Calls func_00498CF8, then `ui_player_leave_menu` for the current context with -1; probably leaves the
   menus altogether. */
void weapon_mod_menu_exit(void) {
    func_00498CF8();
    ui_player_leave_menu(gui_context_current(), -1);
}
