#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 team_upgrade_screen_level_context_mask;

void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */
s32 team_upgrade_screen_get_level(s32);                         /* extern */
extern s32 team_upgrade_screen_level_context_mask;

/* Marks a context in the mask `team_upgrade_screen_level_context_mask` and shows the screen `team_upgrade_screen_get_level` returns on that
   context's GUI page, then reselects the previous page. */
void team_upgrade_screen_show_level(s32 context) {
    s32 previous_context;

    team_upgrade_screen_level_context_mask = team_upgrade_screen_level_context_mask | (1 << context);
    previous_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(team_upgrade_screen_get_level(context));
    gui_queue_screen(team_upgrade_screen_get_level(context));
    gui_context_select(previous_context);
}
