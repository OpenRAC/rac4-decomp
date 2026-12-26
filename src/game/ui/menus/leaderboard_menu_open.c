#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern void *leaderboard_menu_get_screen(s32);
extern void gui_id_base_reset(void *);
extern s32 gui_queue_screen(void *);
extern void ui_play_sound(s32);
u8 D_0021FC11 = 0;

/* Reset the selected slot while preserving the active slot and notification flag. */
void leaderboard_menu_open(s32 index)
{
    s32 saved = gui_context_current();
    gui_context_select(index);
    gui_id_base_reset(leaderboard_menu_get_screen(index));
    gui_queue_screen(leaderboard_menu_get_screen(index));
    gui_context_select(saved);
    if (!D_0021FC11)
        ui_play_sound(11);
    else
        D_0021FC11 = 0;
}
