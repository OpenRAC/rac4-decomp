/* cflags: -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

s32 ui_take_menu_button(s32 arg0);
s32 ui_menu_back(s32 arg0);
void picture_list_move(s32 arg0);
void picture_list_close_all_level(void);
s32 gui_context_current(void);

/* Handles the picture list screen's buttons: code 2 goes back a page, codes 5 and 6 move the
   selection one way or the other and code 13 closes the menu. */
void picture_list_handle_buttons_level(void) {
    s32 move_arg;
    s32 context;
    s32 button;

    move_arg = 0;
    context = gui_context_current();
    button = ui_take_menu_button(6);
    switch (button) {
    case 2:
        ui_menu_back(context);
        break;
    case 5:
        move_arg = 1;
    case 6:
        picture_list_move(move_arg);
        break;
    case 13:
        picture_list_close_all_level();
        break;
    case 1: case 3: case 4: case 7: case 8: case 9: case 10: case 11: case 12: default:
        return;
    }
}
