#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 ui_take_menu_button(s32 mode);
extern void arena_menu_back(void);
extern void arena_menu_move_selection(s32 backward);
extern void arena_menu_confirm_entry(void);
extern void arena_menu_open_skill_points(void);
extern void arena_menu_close_all(void);

/* Handles the arena menu's buttons: dispatches the pressed menu button code to the back, move,
   confirm and screen-opening functions. */
void arena_menu_handle_buttons_level(void)
{
    s32 backward = 1;

    switch (ui_take_menu_button(6)) {
    case 2:
        arena_menu_back();
        break;
    case 5:
        backward = 0;
    case 6:
        arena_menu_move_selection(backward);
        break;
    case 1:
        arena_menu_confirm_entry();
        break;
    case 4:
        arena_menu_open_skill_points();
        break;
    case 13:
        arena_menu_close_all();
        break;
    }
}
