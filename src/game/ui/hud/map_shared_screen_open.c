/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 map_shared_screen_get();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens the shared map screen in UI context 4. */
void map_shared_screen_open(void) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(4);
    gui_id_base_reset(map_shared_screen_get());
    gui_queue_screen(map_shared_screen_get());
    gui_context_select(previous);
}
