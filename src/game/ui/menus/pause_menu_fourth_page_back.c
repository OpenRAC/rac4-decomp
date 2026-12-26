/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 ui_menu_back(s32);
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Return entry of the fourth page: with a nonzero argument it only passes 5 to `ui_player_leave_menu`,
   otherwise it goes back a menu level with a sound. */
void pause_menu_fourth_page_back(void *highlight_only) {
    if (highlight_only != NULL) {
        ui_player_leave_menu(gui_context_current(), 5);
        return;
    }
    ui_play_sound(8);
    ui_menu_back(gui_context_current());
}
