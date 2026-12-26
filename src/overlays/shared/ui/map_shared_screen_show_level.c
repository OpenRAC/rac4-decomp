#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */
s32 map_shared_screen_get_level();                            /* extern */

/* Selects GUI page 4, queues the screen `map_shared_screen_get_level` returns there, then reselects the
   previous page. */
void map_shared_screen_show_level(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(4);
    gui_id_base_reset(map_shared_screen_get_level());
    gui_queue_screen(map_shared_screen_get_level());
    gui_context_select(previous_context);
}
