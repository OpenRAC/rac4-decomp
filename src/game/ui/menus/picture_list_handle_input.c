/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/game.h"
extern s32 gui_context_current(void);
extern s32 ui_take_menu_button(s32);
extern void ui_menu_back(s32);
extern void picture_list_move(s32);
extern void picture_list_exit(void);
/* Dispatches the selected action using the resolved argument. */
void picture_list_handle_input(void)
{
    s32 mode = 0;
    s32 value = gui_context_current();
    switch (ui_take_menu_button(6)) {
    case 1: break;
    case 2: ui_menu_back(value); break;
    case 3: break;
    case 4: break;
    case 5: mode = 1;
    case 6: picture_list_move(mode); break;
    case 7: break;
    case 8: break;
    case 9: break;
    case 10: break;
    case 11: break;
    case 12: break;
    case 13: picture_list_exit(); break;
    }
}
