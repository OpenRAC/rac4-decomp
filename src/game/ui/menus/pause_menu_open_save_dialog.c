#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 ui_list_get_selection(s32);
/* The callee reads two arguments (index, value); these callers also pass a third that the callee overwrites, so it is declared without a parameter list. */
extern void ui_menu_push_page();

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 label;
    s32 callback;
} PauseMenuItem;

typedef struct {
    s32 f0;
    s32 second_page_selection;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x194 - 0x14];
    PauseMenuItem items[8];
    s32 item_count;
} PauseMenuState;

extern PauseMenuState pause_menu_states[];
/* Grabs the current player slot, stores the owner handle in the global player table and registers the slot. */
void pause_menu_open_save_dialog(void) {
    s32 idx;

    idx = gui_context_current();
    pause_menu_states[idx].second_page_selection = ui_list_get_selection(idx);
    ui_menu_push_page(idx, 7, idx * 0x1F8);
}
