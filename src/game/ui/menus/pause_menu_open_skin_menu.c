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
    s32 third_page_selection;
    s32 fC;
    s32 f10;
    u8 pad14[0x194 - 0x14];
    PauseMenuItem items[8];
    s32 item_count;
} PauseMenuState;

extern PauseMenuState pause_menu_states[];
/* The callee reads two arguments (index, value); these callers also pass a third that the callee overwrites, so it is declared without a parameter list. */
extern void ui_menu_push_page();
extern s32 ui_list_get_selection(s32);
extern s32 gui_context_current(void);

/* Stores the owner's updated value in its slot of the per-owner table and re-registers the owner. */
void pause_menu_open_skin_menu(void) {
    s32 owner = gui_context_current();
    s32 value = ui_list_get_selection(owner);
    pause_menu_states[owner].third_page_selection = value;
    ui_menu_push_page(owner, 0x1C, owner * 0x1F8);
}
