/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 model_viewer_menu_get_screen();
s32 model_viewer_menu_set_window();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens the model viewer screen in menu context 0, plays a sound and sets up the model window. */
void model_viewer_menu_open(void) {
    s32 previous_player;

    previous_player = gui_context_current();
    gui_context_select(0);
    gui_id_base_reset(model_viewer_menu_get_screen());
    gui_queue_screen(model_viewer_menu_get_screen());
    gui_context_select(previous_player);
    ui_play_sound(5);
    model_viewer_menu_set_window();
}
