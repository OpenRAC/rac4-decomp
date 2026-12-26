#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_play_sound();                                 /* extern */
void model_viewer_menu_set_window();                                  /* extern */
void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */
s32 model_viewer_screen_get_level();                            /* extern */

/* Shows the screen `model_viewer_screen_get_level` returns on GUI page 0, probably plays menu sound 5 and sets
   up the model viewer window. */
void model_viewer_screen_show_level(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(0);
    gui_id_base_reset(model_viewer_screen_get_level());
    gui_queue_screen(model_viewer_screen_get_level());
    gui_context_select(previous_context);
    ui_play_sound(5);
    model_viewer_menu_set_window();
}
