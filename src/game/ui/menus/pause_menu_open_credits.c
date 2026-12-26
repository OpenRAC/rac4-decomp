#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Stores `ui_list_get_selection`'s result at offset 0xC of the 0x1F8-byte slot of `pause_menu_states_short` for the current owner and calls `game_state_request` with category 9. */
extern void game_state_request(s32, s32, s32, s32, s32);
extern s32 ui_list_get_selection(s32 arg0);
extern s32 gui_context_current(void);
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fourth_page_selection;
    s8 pad[0x1F8 - 16];
} PauseMenuState;
extern PauseMenuState pause_menu_states_short[];

/* Stores the value from `ui_list_get_selection` in the +0xC word of the current player's menu record and
   calls `game_state_request` with 9, 1, 0, 0, 0. */
void pause_menu_open_credits(void) {
    s32 player = gui_context_current();
    s32 value = ui_list_get_selection(player);
    pause_menu_states_short[player].fourth_page_selection = value;
    game_state_request(9, 1, 0, 0, 0);
}
