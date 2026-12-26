#include "common.h"
#include "names/game.h"

extern s32 ui_take_menu_button(s32 mode);
extern void star_map_back(void);
extern void destination_menu_move_cursor(s32 backward);
extern void star_map_confirm_entry(void);
extern void star_map_open_level_challenges(void);
extern void star_map_close_all(void);

/* Reads menu input 6 and acts on it: back, moving the list, confirming, a secondary action or
   closing. */
void star_map_handle_input(void)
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
