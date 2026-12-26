/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 item_select_get_screen(s32);
s32 item_select_setup_models();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Selects the given player's GUI context, passes the screen from `item_select_get_screen` to `gui_id_base_reset`
   and `gui_queue_screen`, restores the previous context and calls `ui_play_sound`. */
void item_select_register(s32 a0) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(a0);
    gui_id_base_reset(item_select_get_screen(a0));
    gui_queue_screen(item_select_get_screen(a0));
    gui_context_select(temp_s1);
    ui_play_sound(5);
    item_select_setup_models();
}
