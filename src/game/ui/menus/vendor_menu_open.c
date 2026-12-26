/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 vendor_menu_get_screen();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens the screen from `vendor_menu_get_screen` in context 0 and restores the previous context. */
void vendor_menu_open(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(0);
    gui_id_base_reset(vendor_menu_get_screen());
    gui_queue_screen(vendor_menu_get_screen());
    gui_context_select(previous_context);
}
