#include "common.h"
#include "names/game.h"
extern s32 func_004983E8(s32);
extern void challenge_menu_select_row(void);
extern void func_004C72E0(void);
extern void challenge_menu_move_cursor(s32);
extern void func_004C77E8(void);
extern void func_004C73E8(void);

/* Dispatches the current menu event: confirm, cancel, cursor moves, event 4 or exit. */
void challenge_menu_handle_input(void)
{
    s32 direction = 0;
    switch (func_004983E8(6)) {
    case 1:
        challenge_menu_select_row();
        break;
    case 2:
        func_004C72E0();
        break;
    case 5:
        direction = 1;
    case 6:
        challenge_menu_move_cursor(direction);
        break;
    case 4:
        func_004C77E8();
        break;
    case 13:
        func_004C73E8();
        break;
    }
}
