/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_mode1_screen_get(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Switches to a GUI context, resets and opens its screen from `ui_mode1_screen_get`, then restores the
   previous context. */
void ui_mode1_screen_open(s32 context) {
    s32 saved_context;

    saved_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(ui_mode1_screen_get(context));
    gui_queue_screen(ui_mode1_screen_get(context));
    gui_context_select(saved_context);
}
