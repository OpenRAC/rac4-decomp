/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hud_popup_shared_screen_get();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens the shared popup screen in UI context 4. */
void hud_popup_shared_open(void) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(4);
    gui_id_base_reset(hud_popup_shared_screen_get());
    gui_queue_screen(hud_popup_shared_screen_get());
    gui_context_select(previous);
}
