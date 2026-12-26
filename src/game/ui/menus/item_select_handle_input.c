#include "common.h"
#include "names/game.h"

s32 gui_context_current(void);
s32 ui_take_menu_button(s32);
void func_004CC208(void);
void ui_menu_back(s32);
void item_select_move(s32);
void item_select_exit(void);

// Dispatch on `ui_take_menu_button`(6) - 1 for the current owner: 0 runs func_004CC208,
// 1 runs `ui_menu_back`, 4 to 7 run `item_select_move` with 0 to 3 and 12 runs
// `item_select_exit`.
void item_select_handle_input(void) {
    s32 owner = gui_context_current();
    s32 state = ui_take_menu_button(6) - 1;
    switch (state) {
    case 0: func_004CC208(); break;
    case 1: ui_menu_back(owner); break;
    case 6: item_select_move(2); break;
    case 7: item_select_move(3); break;
    case 4: item_select_move(0); break;
    case 5: item_select_move(1); break;
    case 12: item_select_exit(); break;
    }
}
