#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern s32 ui_take_menu_button(s32 group);
extern void ui_menu_back(s32 context);
extern void tip_menu_move(s32 forward);
extern void tip_menu_exit(void);
extern void tip_menu_replay_selected(void);
/* Handles the buttons on the tip list: confirm replays the tip, cancel closes, up and down move,
   and action 13 closes too. */
void tip_menu_handle_input(void)
{
    s32 forward = 0;
    s32 player = gui_context_current();

    switch (ui_take_menu_button(6)) {
    case 1:
        tip_menu_replay_selected();
        break;
    case 2:
        ui_menu_back(player);
        break;
    case 5:
        forward = 1;
    case 6:
        tip_menu_move(forward);
        break;
    case 13:
        tip_menu_exit();
        break;
    }
}
