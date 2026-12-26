#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 map_screen_get(s32);
s32 map_shared_screen_open();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);
extern s32 map_state_short_view[];
#define D_308B60 (D_308B60_[0])

/* Opens a player's map screen, opening the shared one first if no player had it. */
void map_screen_open(s32 player) {
    s32 previous;

    if (map_state_short == 0) {
        map_shared_screen_open();
    }
    map_state_short |= 1 << player;
    previous = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(map_screen_get(player));
    gui_queue_screen(map_screen_get(player));
    gui_context_select(previous);
}
