#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_window_detach(s32, s32, s32);
extern void ui_window_hide(s32, s32);
extern void ui_box_detach(s32, s32, s32, s32);
extern void ui_box_hide(s32, s32);
extern volatile s32 difficulty_menu_gui_short;
extern s32 difficulty_menu_screens_short[];

// Process and update state
void difficulty_menu_close(s32 arg0) {
    ui_window_detach(arg0, 1, difficulty_menu_gui_short);
    ui_window_hide(arg0, 1);
    ui_box_detach(arg0, 3, difficulty_menu_gui_short, 0);
    ui_box_hide(arg0, 3);
    difficulty_menu_screens_short[(u32)arg0 * 0x1C / 4] = 2;
}
