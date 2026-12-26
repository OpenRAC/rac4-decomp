#include "common.h"
#include "names/game.h"

extern s32 ui_take_menu_button(s32 mode);
extern s32 gui_context_current(void);
extern void ui_menu_back(s32 context);
extern void options_menu_step_tab_value(s32 forward);
extern void options_menu_cycle_tab(s32 forward);
extern void options_menu_close_all(void);

/* Reads menu input 6 and acts on it: back, tab changes (`options_menu_cycle_tab` and `options_menu_step_tab_value`) or
   closing the menus. */
void options_menu_handle_input(void)
{
    s32 forward = 0;

    switch (ui_take_menu_button(6)) {
    case 2:
        ui_menu_back(gui_context_current());
        break;
    case 7:
        forward = 1;
    case 1:
    case 8:
        options_menu_step_tab_value(forward);
        break;
    case 5:
        forward = 1;
    case 6:
        options_menu_cycle_tab(forward);
        break;
    case 13:
        options_menu_close_all();
        break;
    }
}
