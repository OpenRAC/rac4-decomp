/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_overlays_show_enabled(s32);
s32 ui_boxes_set_count(s32, s32);
s32 ui_windows_set_count(s32, s32);
s32 gui_context_current();

/* Enter handler of the screen: empties the current context's boxes and windows and calls
   `ui_overlays_show_enabled`. */
void ui_mode1_screen_enter(s32 a0) {
    s32 context;

    context = gui_context_current();
    ui_boxes_set_count(context, 0);
    ui_windows_set_count(context, 0);
    ui_overlays_show_enabled(context);
}
