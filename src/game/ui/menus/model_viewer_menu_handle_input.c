#include "common.h"
#include "names/game.h"

extern s32 ui_take_menu_button(s32 mode);
extern void model_viewer_menu_move(s32 next);
extern void model_viewer_menu_set_spin(s32 direction);
extern void model_viewer_menu_back(void);
extern void model_viewer_menu_exit(void);

/* Reads the menu button and moves the list, changes the model spin, goes back or exits. */
void model_viewer_menu_handle_input(void)
{
    s32 direction = 0;

    switch (ui_take_menu_button(6)) {
    case 7:
        direction = 1;
    case 8:
        model_viewer_menu_move(direction);
        break;
    case 5:
        model_viewer_menu_set_spin(2);
        break;
    case 6:
        model_viewer_menu_set_spin(1);
        break;
    case 1:
        model_viewer_menu_set_spin(3);
        break;
    case 3:
        model_viewer_menu_set_spin(4);
        break;
    case 2:
        model_viewer_menu_back();
        break;
    case 13:
        model_viewer_menu_exit();
        break;
    }
}
