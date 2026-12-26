#include "common.h"
#include "names/game.h"
extern s32 ui_take_menu_button(s32 mode);
extern void shop_menu_confirm(void);
extern void shop_menu_back(void);
extern void shop_menu_move(s32 next);
extern void shop_menu_exit(void);

/* Reads the menu button and runs the confirm, back, list movement or exit action of the shop
   screen. */
void shop_menu_handle_input(void)
{
    s32 direction = 0;

    switch (ui_take_menu_button(6)) {
    case 1:
        shop_menu_confirm();
        break;
    case 2:
        shop_menu_back();
        break;
    case 5:
        direction = 1;
    case 6:
        shop_menu_move(direction);
        break;
    case 13:
        shop_menu_exit();
        break;
    }
}
