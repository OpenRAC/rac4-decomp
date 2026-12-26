#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_play_sound();                                 /* extern */
void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */
s32 level_challenge_screen_get_level(s32);                         /* extern */

/* Shows the level challenge list screen on a context's GUI page, then reselects the previous
   page. Then probably plays menu sound 0xB. */
void level_challenge_screen_show_level(s32 context) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(level_challenge_screen_get_level(context));
    gui_queue_screen(level_challenge_screen_get_level(context));
    gui_context_select(previous_context);
    ui_play_sound(0xB);
}
