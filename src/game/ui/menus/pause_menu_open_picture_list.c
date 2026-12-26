/* cflags: -G0 */
/* C adapted from rac4-decomp `pause_menu_open_help_log` (commit 5d517a2) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"


typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 label;
    s32 callback;
} PauseMenuItem;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 fifth_page_selection;
    u8 pad14[0x194 - 0x14];
    PauseMenuItem items[8];
    s32 item_count;
} PauseMenuState;

extern PauseMenuState pause_menu_states[];
extern s32 gui_context_current(void);
extern s32 ui_list_get_selection(s32);
/* The callee reads two arguments (index, value); these callers also pass a third that the callee overwrites, so it is declared without a parameter list. */
extern void ui_menu_push_page();

/* Refreshes the +0x10 word of the current player's 0x1F8-byte record, then notifies the owner. */

/* Stores the value from `ui_list_get_selection` in the +0x10 word of the current player's 0x1F8-byte menu
   record, then pushes menu screen 0x13. */
void pause_menu_open_picture_list(void) {
    s32 player = gui_context_current();
    pause_menu_states[player].fifth_page_selection = ui_list_get_selection(player);
    ui_menu_push_page(player, 0x13, player * 0x1F8);
}
