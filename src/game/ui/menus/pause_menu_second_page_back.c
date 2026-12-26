#include "common.h"
#include "names/game.h"

/* Sets the flag byte D_0021F7E8 and runs the menu helpers; arg0 nonzero takes the other branch. */
extern void ui_play_sound(s32 arg0);
extern void ui_menu_back(s32);
extern void ui_player_leave_menu(s32 arg0, s32 arg1);
extern s32 gui_context_current(void);

s8 D_0021F7E8 = 0;

/* Return entry of the second page: with a nonzero argument it only passes 5 to `ui_player_leave_menu`,
   otherwise it goes back a menu level with a sound and keeps the open sound enabled. */
void pause_menu_second_page_back(s32 highlight_only) {
    if (highlight_only != 0) {
        ui_player_leave_menu(gui_context_current(), 5);
        return;
    }
    ui_play_sound(8);
    ui_menu_back(gui_context_current());
    D_0021F7E8 = 1;
}
