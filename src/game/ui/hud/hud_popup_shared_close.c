/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hud_popup_shared_screen_get();
s32 gui_id_base_clear(s32);
s32 gui_context_select(s32);
s32 gui_context_current();

/* Closes the shared popup screen in UI context 4. */
void hud_popup_shared_close(void) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(4);
    gui_id_base_clear(hud_popup_shared_screen_get());
    gui_context_select(previous);
}
