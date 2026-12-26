/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 skin_menu_get_screen();
s32 skin_menu_create_model();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens the skin screen in menu context 0, plays a sound and creates its character models. */
void skin_menu_open(s32 player) {
    s32 previous_player;

    previous_player = gui_context_current();
    gui_context_select(0);
    gui_id_base_reset(skin_menu_get_screen());
    gui_queue_screen(skin_menu_get_screen());
    gui_context_select(previous_player);
    ui_play_sound(5);
    skin_menu_create_model();
}
