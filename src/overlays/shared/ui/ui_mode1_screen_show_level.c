#include "common.h"
#include "names/game.h"
#include "names/levels.h"

s32 ui_mode1_screen_get(s32);                             /* extern */
void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */

/* Shows the screen `ui_mode1_screen_get` gives for a context on that context's GUI page, then reselects
   the previous page. */
void ui_mode1_screen_show_level(s32 context) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(ui_mode1_screen_get(context));
    gui_queue_screen(ui_mode1_screen_get(context));
    gui_context_select(previous_context);
}
