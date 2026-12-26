/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00498CF8();
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Sets a byte flag through func_00498CF8 and leaves the menus of the current player. */
void picture_gallery_menu_exit(void) {
    func_00498CF8();
    ui_player_leave_menu(gui_context_current(), -1);
}
