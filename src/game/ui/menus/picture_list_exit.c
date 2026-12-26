/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00498CF8();
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Calls func_00498CF8, then `ui_player_leave_menu` with the current GUI context and -1; probably closes
   the picture list screen. */
void picture_list_exit(void) {
    func_00498CF8();
    ui_player_leave_menu(gui_context_current(), -1);
}
