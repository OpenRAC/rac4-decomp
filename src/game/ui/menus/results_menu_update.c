#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 results_menus_short[];
extern s32 ui_list_update(void *a0);
extern void results_menu_handle_input(void);
extern void results_menu_update_highlight(void);
extern void results_menu_fill_list(void);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);

/* Per-frame update of the current player's results screen: runs its state, updates the list and
   refreshes what the dirty bits ask for. */
void results_menu_update(s32 screen) {
    s32 *page = (s32 *)(gui_context_current() * 0x528 + results_menus_short);

    switch (page[0]) {
    case 0:
        page[0] = 2;
        break;
    case 1:
        gui_id_base_clear(screen);
        break;
    case 2:
        results_menu_handle_input();
        break;
    }
    if (page[1] & 1) {
        results_menu_fill_list();
    }
    ui_list_update((u8 *)page + 0x4BC);
    if (page[1] & 2) {
        results_menu_update_highlight();
    }
}
