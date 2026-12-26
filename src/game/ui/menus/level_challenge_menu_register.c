/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 level_challenge_menu_get_screen(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Selects the given player's GUI context, passes the screen from `level_challenge_menu_get_screen` to `gui_id_base_reset`
   and `gui_queue_screen`, restores the previous context and calls `ui_play_sound`. */
void level_challenge_menu_register(s32 arg0) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(arg0);
    gui_id_base_reset(level_challenge_menu_get_screen(arg0));
    gui_queue_screen(level_challenge_menu_get_screen(arg0));
    gui_context_select(temp_s1);
    ui_play_sound(0xB);
}
