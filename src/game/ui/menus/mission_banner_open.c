#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 mission_banner_get_screen();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);
extern u8 mission_banner_open_count;

/* Increments the reference count of the mission banner overlay, opening it on the first use. */
void mission_banner_open(void) {
    s32 previous_context;

    if (mission_banner_open_count == 0) {
        previous_context = gui_context_current();
        gui_context_select(4);
        gui_id_base_reset(mission_banner_get_screen());
        gui_queue_screen(mission_banner_get_screen());
        gui_context_select(previous_context);
    }
    mission_banner_open_count += 1;
}
