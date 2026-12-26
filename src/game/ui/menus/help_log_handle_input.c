/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/game.h"
extern int ui_take_menu_button(int);
extern void ui_menu_back(int);
extern void help_log_move(int);
extern void help_log_exit(void);
extern int gui_context_current(void);
/* Dispatches the current mode to its corresponding handler. */
void help_log_handle_input(void)
{
    int enabled = 0;
    int index = gui_context_current();
    switch (ui_take_menu_button(6)) {
    case 1: break;
    case 2: ui_menu_back(index); break;
    case 3: break;
    case 4: break;
    case 5: enabled = 1;
    case 6: help_log_move(enabled); break;
    case 7: break;
    case 8: break;
    case 9: break;
    case 10: break;
    case 11: break;
    case 12: break;
    case 13: help_log_exit(); break;
    }
}
