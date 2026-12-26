/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 controls_page_get_screen(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Under the given player's context, registers the controls page, clears its handle and activates
   it, then plays menu sound 11. */
void controls_page_open(s32 player) {
    s32 saved_player;

    saved_player = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(controls_page_get_screen(player));
    gui_queue_screen(controls_page_get_screen(player));
    gui_context_select(saved_player);
    ui_play_sound(0xB);
}
