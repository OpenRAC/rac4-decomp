/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_overlay_screen_get(s32);
s32 gui_id_base_clear(s32);
s32 gui_context_current();
s32 gui_set_next_screen(s32);

/* Exit handler of the screen: activates the context's screen from `ui_overlay_screen_get` and stops this
   one. */
void ui_mode1_screen_exit(s32 screen) {
    gui_set_next_screen(ui_overlay_screen_get(gui_context_current()));
    gui_id_base_clear(screen);
}
