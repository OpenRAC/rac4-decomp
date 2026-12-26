#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern char results_menus[];
extern int gui_context_current_pal(void);
extern void gui_id_base_clear(void *), results_menu_handle_input(void), results_menu_fill_list(void), results_menu_update_highlight(void);
extern int ui_list_update(void *);
/* Per-frame update of the current player's results screen: runs its state, updates the list and
   refreshes what the dirty bits ask for. */
void results_menu_update(void *descriptor)
{
    char *p = results_menus + gui_context_current_pal() * 0x528;
    switch (*(int *)p) {
    case 0:
        *(int *)p = 2;
        break;
    case 1:
        gui_id_base_clear(descriptor);
        break;
    case 2:
        results_menu_handle_input();
        break;
    }
    if (*(int *)(p + 4) & 1)
        results_menu_fill_list();
    ui_list_update(p + 0x4BC);
    if (*(int *)(p + 4) & 2)
        results_menu_update_highlight();
}
