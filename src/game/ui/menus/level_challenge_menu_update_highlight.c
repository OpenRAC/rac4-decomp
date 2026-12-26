#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int gui_context_current(void);
extern char challenge_menu_screens[];
extern void ui_list_get_selected_rect(void *, float *, float *, float *, float *);
extern void ui_box_set_rect(int, int, int, float, float, float, float);
/* Takes the rectangle of the selected row of the current player's level challenge list screen
   from its list, hands it to `ui_box_set_rect` and clears dirty bit 4. */
void level_challenge_menu_update_highlight(void)
{
    float a, b, c, d;
    int i = gui_context_current();
    char *p = challenge_menu_screens + i * 0x103C;
    ui_list_get_selected_rect(p + 0xF90, &a, &b, &c, &d);
    ui_box_set_rect(i, 0, 0, a, b, c, d);
    *(int *)(p + 8) &= ~4;
}
