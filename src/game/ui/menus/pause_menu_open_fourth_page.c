#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Stores `ui_list_get_selection`'s result at offset 8 of the 0x1F8-byte slot of `pause_menu_states_short` for the current owner, clears D_0021F7E8 and registers the owner with count 0x16. */
extern void ui_play_sound(s32 arg0);
extern void ui_menu_push_page(s32 param, s32 count);
extern s32 ui_list_get_selection(s32 arg0);
extern s32 gui_context_current(void);
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s8 pad[0x1F8 - 12];
} PauseMenu;
extern PauseMenu pause_menu_states_short[];
s8 D_0021F7E8 = 0;

/* Stores the value from `ui_list_get_selection` in the +8 word of the current player's menu record, clears
   D_0021F7E8, pushes menu screen 0x16 and plays menu sound 6. */
void pause_menu_open_fourth_page(void) {
    s32 player = gui_context_current();
    s32 value = ui_list_get_selection(player);
    D_0021F7E8 = 0;
    pause_menu_states_short[player].f8 = value;
    ui_menu_push_page(player, 0x16);
    ui_play_sound(6);
}
