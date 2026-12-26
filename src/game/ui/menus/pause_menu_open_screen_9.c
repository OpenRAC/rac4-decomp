/* cflags: -G0 */
/* C adapted from rac4-decomp `pause_menu_open_av_options` (commit 5d517a2) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"


extern s32 gui_context_current(void);
extern s32 ui_list_get_selection(s32);
/* The callee reads two arguments (index, value); these callers also pass a third that the callee overwrites, so it is declared without a parameter list. */
extern void ui_menu_push_page();

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
} PauseMenuItem;

typedef struct {
    s32 f0;
    s32 saved_selection;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x194 - 0x14];
    PauseMenuItem items[8];
    s32 item_count;
} PauseMenuState;

extern PauseMenuState pause_menu_states[];
/* Registers a new vehicle for the current player index in the global table. */

/* Menu entry: saves the player's list selection for the second page and opens menu screen 9. */
void pause_menu_open_screen_9(void) {
    s32 player = gui_context_current();
    s32 selection = ui_list_get_selection(player);
    s32 off = player * 0x1F8;
    pause_menu_states[player].saved_selection = selection;
    ui_menu_push_page(player, 0x9, off);
}
