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

// Sets up the current player's slot in the global player table and notifies the game about it.
void pause_menu_open_help_log(void) {
    s32 idx = gui_context_current();
    pause_menu_states[idx].fifth_page_selection = ui_list_get_selection(idx);
    ui_menu_push_page(idx, 0x12, idx * 0x1F8);
}
