/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 dpad_hud_screen_get(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens the d-pad panel for a player: selects that player's gui context, hands the panel's
   descriptor to the page and queues it, then restores the context. */
void dpad_hud_open(s32 player) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(dpad_hud_screen_get(player));
    gui_queue_screen(dpad_hud_screen_get(player));
    gui_context_select(previous_context);
}
