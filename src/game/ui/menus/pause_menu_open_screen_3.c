#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Stores the result of `ui_list_get_selection` into the `pause_menu_states_short` slot for the current index, clears D_0021F7E8, then calls `ui_menu_push_page` with count 3. */
extern void ui_menu_push_page(s32 param, s32 count);
extern s32 ui_list_get_selection(s32 arg0);
extern s32 gui_context_current(void);
extern s32 pause_menu_states_short[];
s8 D_0021F7E8 = 0;

/* Menu entry: saves the player's list selection for the main page and opens menu screen 3. */
void pause_menu_open_screen_3(void) {
    s32 player;
    s32 selection;

    player = gui_context_current();
    selection = ui_list_get_selection(player);
    D_0021F7E8 = 0;
    *(s32 *)((u8 *)pause_menu_states_short + player * 0x1F8) = selection;
    ui_menu_push_page(player, 3);
}
