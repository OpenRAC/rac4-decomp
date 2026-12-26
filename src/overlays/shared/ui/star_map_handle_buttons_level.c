#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 ui_take_menu_button(s32 mode);
extern void star_map_back(void);
extern void destination_menu_move_cursor(s32 backward);
extern void star_map_confirm_entry(void);
extern void star_map_open_level_challenges(void);
extern void star_map_close_all(void);

/* Handles the star map's buttons: dispatches the pressed menu button code to back, move cursor,
   confirm and close. */
void star_map_handle_buttons_level(void)
{
    s32 backward = 1;

    switch (ui_take_menu_button(6)) {
    case 2:
        star_map_back();
        break;
    case 5:
        backward = 0;
    case 6:
        destination_menu_move_cursor(backward);
        break;
    case 1:
        star_map_confirm_entry();
        break;
    case 4:
        star_map_open_level_challenges();
        break;
    case 13:
        star_map_close_all();
        break;
    }
}
