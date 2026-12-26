#include "common.h"
#include "names/game.h"

extern void ui_play_sound(s32);
extern void ui_menu_back(s32);
extern void ui_player_leave_menu(s32 arg0, s32 arg1);
extern s32 gui_context_current(void);

s8 D_0021F7E8 = 0;

// Sets a gameplay flag byte and plays the menu sound when arg0 is nonzero.
void pause_menu_third_page_back(s32 arg0) {
    if (arg0 != 0) {
        ui_player_leave_menu(gui_context_current(), 5);
        return;
    }
    ui_play_sound(8);
    ui_menu_back(gui_context_current());
    D_0021F7E8 = 1;
}
