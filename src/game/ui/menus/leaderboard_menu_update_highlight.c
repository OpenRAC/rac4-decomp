#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void ui_list_get_selected_rect(void *, f32 *, f32 *, f32 *, f32 *);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern void ui_box_hide(s32, s32);
extern char leaderboard_menus[];
u8 leaderboard_highlight_visible = 0;

/* Moves the highlight box to the selected row, or hides it when no row was chosen, and clears
   dirty bit 2. */
void leaderboard_menu_update_highlight(void)
{
    f32 a, b, c, d;
    s32 player = gui_context_current();
    char *page = leaderboard_menus + player * 0x528;
    if (leaderboard_highlight_visible) {
        ui_list_get_selected_rect(page + 0x4BC, &a, &b, &c, &d);
        ui_box_set_rect(player, 0, 0, a, b, c, d);
    } else {
        ui_box_hide(player, 0);
    }
    *(s32 *)(page + 4) &= ~2;
}
