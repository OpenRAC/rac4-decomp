#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 meter_overlay_screen_get();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);
extern s32 meter_overlay_state_short_view[];
#define D_309840 (D_309840_[0])

/* Adds a player to the meter overlay's viewer mask, opening the overlay when the mask was empty. */
void meter_overlay_open(s32 player) {
    s32 previous_context;

    if (meter_overlay_state_short == 0) {
        previous_context = gui_context_current();
        gui_context_select(4);
        gui_id_base_reset(meter_overlay_screen_get());
        gui_queue_screen(meter_overlay_screen_get());
        gui_context_select(previous_context);
    }
    meter_overlay_state_short |= 1 << player;
}
