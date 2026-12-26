#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 gui_context_current(void);
void ui_box_detach(s32, s32, s32, s32);
void results_menu_release(void);
void ui_menu_enter_pending_page(s32);
extern u8 results_menus_short[];
extern s32 results_menu_gui_short;

// Reset the entry `gui_context_current` returns (its +4 word in the 0x528-byte table at
// `results_menus_short`) and run the three follow-up calls for it.
void results_menu_shutdown(void) {
    s32 index = gui_context_current();
    u8 *base = results_menus_short;
    *(s32 *)(base + index * 0x528 + 4) = 0;
    ui_box_detach(index, 0, results_menu_gui_short, 0);
    results_menu_release();
    ui_menu_enter_pending_page(index);
}
