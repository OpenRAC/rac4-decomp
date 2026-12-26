#include "common.h"
#include "names/game.h"
extern s32 ui_take_menu_button(s32);
extern void skin_menu_confirm(void);
extern void skin_menu_back(void);
extern void skin_menu_move(s32);
extern void skin_menu_exit(void);
extern void skin_menu_select_player(s32);

/* Reads the menu button and runs the confirm, back, list movement, player switch or exit action
   of the skin screen. */
void skin_menu_handle_input(void)
{
    s32 direction = 0;
    switch (ui_take_menu_button(6)) {
    case 1:
        skin_menu_confirm();
        break;
    case 2:
        skin_menu_back();
        break;
    case 5:
        direction = 1;
    case 6:
        skin_menu_move(direction);
        break;
    case 13:
        skin_menu_exit();
        break;
    case 9:
        skin_menu_select_player(0);
        break;
    case 11:
        skin_menu_select_player(1);
        break;
    }
}
