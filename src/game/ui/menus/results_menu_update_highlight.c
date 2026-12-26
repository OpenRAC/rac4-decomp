#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int gui_context_current(void);
extern char results_menus[];
extern void ui_list_get_selected_rect(void *, float *, float *, float *, float *);
extern void ui_box_set_rect(int, int, int, float, float, float, float);
/* Moves the highlight box to the selected row of the current player's results list and clears
   dirty bit 2. */
void results_menu_update_highlight(void)
{
    float a, b, c, d;
    int player = gui_context_current();
    char *page = results_menus + player * 0x528;
    ui_list_get_selected_rect(page + 0x4BC, &a, &b, &c, &d);
    ui_box_set_rect(player, 0, 0, a, b, c, d);
    *(int *)(page + 4) &= ~2;
}
