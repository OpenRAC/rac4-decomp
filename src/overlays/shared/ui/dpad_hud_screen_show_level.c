#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */
s32 dpad_hud_screen_get_level(s32);                         /* extern */

/* Shows the d-pad panel screen on a context's GUI page, then reselects the previous page. */
void dpad_hud_screen_show_level(s32 context) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(dpad_hud_screen_get_level(context));
    gui_queue_screen(dpad_hud_screen_get_level(context));
    gui_context_select(previous_context);
}
