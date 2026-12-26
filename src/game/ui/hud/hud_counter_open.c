/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hud_counter_screen_get(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens a player's counter HUD screen; the counter is probably bolts. */
void hud_counter_open(s32 player) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(hud_counter_screen_get(player));
    gui_queue_screen(hud_counter_screen_get(player));
    gui_context_select(previous);
}
