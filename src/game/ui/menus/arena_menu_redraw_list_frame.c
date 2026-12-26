#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void ui_list_get_selected_rect(void *, f32 *, f32 *, f32 *, f32 *);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern char arena_menus[];

/* Reads the list's rectangle, passes it to `ui_box_set_rect` and clears redraw flag 4. */
void arena_menu_redraw_list_frame(void)
{
    f32 x0, y0, x1, y1;
    s32 player = gui_context_current();
    char *menu = arena_menus + player * 0x534;
    ui_list_get_selected_rect(menu + 0x4C8, &x0, &y0, &x1, &y1);
    ui_box_set_rect(player, 0, 0, x0, y0, x1, y1);
    *(s32 *)(menu + 4) &= ~4;
}
