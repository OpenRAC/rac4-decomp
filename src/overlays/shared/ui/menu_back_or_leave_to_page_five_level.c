#include "common.h"
#include "names/game.h"
#include "names/levels.h"

/* Sets the flag byte D_0021F0B8 and runs the menu helpers; arg0 nonzero takes the other branch. */
extern void ui_play_sound(s32 arg0);
extern void ui_menu_back(s32);
extern void ui_player_leave_menu(s32 arg0, s32 arg1);
extern s32 gui_context_current(void);

s8 D_0021F0B8 = 0;

/* With a nonzero argument sends the current context's menu to page 5. Otherwise probably plays
   menu sound 8, goes back one menu page and sets D_0021F0B8. */
void menu_back_or_leave_to_page_five_level(s32 to_page_5) {
    if (to_page_5 != 0) {
        ui_player_leave_menu(gui_context_current(), 5);
        return;
    }
    ui_play_sound(8);
    ui_menu_back(gui_context_current());
    D_0021F0B8 = 1;
}
