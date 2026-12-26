#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Stores `ui_list_get_selection`'s result in the 0x1F8-byte slot of `pause_menu_states_short` for the current owner, clears D_0021F7E8 and registers the owner with count 0x1E. */
extern void ui_play_sound(s32 arg0);
extern void ui_menu_push_page(s32 param, s32 count);
extern s32 ui_list_get_selection(s32 arg0);
extern s32 gui_context_current(void);
extern s8 pause_menu_states_short[];
s8 D_0021F7E8 = 0;

/* Menu entry: saves the player's list selection for the main page and opens menu screen 30 and
   plays UI sound 7. */
void pause_menu_open_screen_30(void) {
    s32 player = gui_context_current();
    s32 selection = ui_list_get_selection(player);
    D_0021F7E8 = 0;
    *(s32 *)(pause_menu_states_short + player * 0x1F8) = selection;
    ui_menu_push_page(player, 0x1E);
    ui_play_sound(7);
}
