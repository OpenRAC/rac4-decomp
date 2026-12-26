#include "common.h"
#include "names/game.h"

extern s32 ui_take_menu_button(s32 mode);
extern void arena_menu_back(void);
extern void arena_menu_move_selection(s32 backward);
extern void arena_menu_confirm_entry(void);
extern void arena_menu_open_skill_points(void);
extern void arena_menu_close_all(void);

/* Reads menu input 6 and acts on it: back, moving the list, confirming, a secondary action or
   closing. */
void arena_menu_handle_input(void)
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
