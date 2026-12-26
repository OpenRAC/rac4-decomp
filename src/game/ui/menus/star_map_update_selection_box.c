#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void ui_list_get_selected_rect(void *, f32 *, f32 *, f32 *, f32 *);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern char star_map_menus[];

/* Applies four values from the active record and clears its flag. */
void star_map_update_selection_box(void)
{
    s32 context = gui_context_current();
    char *menu = star_map_menus + context * 600;
    f32 x0, x1, x2, x3;
    ui_list_get_selected_rect(menu + 492, &x0, &x1, &x2, &x3);
    ui_box_set_rect(context, 0, 0, x0, x1, x2, x3);
    *(s32 *)(menu + 4) &= ~1;
}
