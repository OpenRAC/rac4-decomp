#include "common.h"
#include "names/game.h"
extern s32 ui_take_menu_button(s32);
extern void challenge_menu_select_row(void);
extern void challenge_menu_cancel(void);
extern void challenge_menu_move_cursor(s32);
extern void challenge_menu_open_screen_21(void);
extern void challenge_menu_exit(void);

/* Dispatches the current menu event: confirm, cancel, cursor moves, event 4 or exit. */
void challenge_menu_handle_input(void)
{
    s32 direction = 0;
    switch (ui_take_menu_button(6)) {
    case 1:
        challenge_menu_select_row();
        break;
    case 2:
        challenge_menu_cancel();
        break;
    case 5:
        direction = 1;
    case 6:
        challenge_menu_move_cursor(direction);
        break;
    case 4:
        challenge_menu_open_screen_21();
        break;
    case 13:
        challenge_menu_exit();
        break;
    }
}
