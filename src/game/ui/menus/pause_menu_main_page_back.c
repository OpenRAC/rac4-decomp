/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 ui_player_leave_menu(s32, s32);
s32 gui_context_current();

/* Return entry of the main page: with a nonzero argument it only passes 5 to `ui_player_leave_menu`,
   otherwise it plays UI sound 5 and passes -1. */
void pause_menu_main_page_back(void *highlight_only) {
    if (highlight_only != NULL) {
        ui_player_leave_menu(gui_context_current(), 5);
        return;
    }
    ui_play_sound(5);
    ui_player_leave_menu(gui_context_current(), -1);
}
