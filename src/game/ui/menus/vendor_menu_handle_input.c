#include "common.h"
#include "names/game.h"

extern s32 ui_take_menu_button(s32 mode);
extern void vendor_menu_select_item(void);
extern void vendor_menu_exit(void);
extern void vendor_menu_move_selection(s32 forward);

/* Dispatches the current menu event: confirm, cancel or exit, and cursor moves. */
void vendor_menu_handle_input(void)
{
    s32 forward = 0;

    switch (ui_take_menu_button(6)) {
    case 1:
        vendor_menu_select_item();
        break;
    case 2:
    case 13:
        vendor_menu_exit();
        break;
    case 5:
        forward = 1;
    case 6:
        vendor_menu_move_selection(forward);
        break;
    }
}
