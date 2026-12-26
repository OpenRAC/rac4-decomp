/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00498CF8();
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();
extern s8 D_0021FC11_[];
#define D_0021FC11 (D_0021FC11_[0])

/* Clears a byte flag, sets another through func_00498CF8 and leaves the menus of the current
   player. */
void results_menu_exit(void) {
    D_0021FC11 = 0;
    func_00498CF8();
    ui_player_leave_menu(gui_context_current(), -1);
}
