#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Marks a table slot as in use, bumps the global counter, then dispatches the slot. */
extern u8 ui_menu_states_short[];
extern s32 ui_menu_open_count;
extern void ui_menu_run_page_enter_handler(s32 arg0);

/* Marks a player's menu as open, counts it and calls `ui_menu_run_page_enter_handler`. */
void ui_menu_open(s32 player) {
    s32 offset;
    u8 *menu;

    offset = player * 0x3C;
    menu = ui_menu_states_short + offset;

    if (menu[0] == 0) {
        menu[0] = 1;
        ui_menu_open_count++;
        ui_menu_run_page_enter_handler(player);
    }
}
