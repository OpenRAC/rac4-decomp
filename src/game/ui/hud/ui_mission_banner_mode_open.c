/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 mission_banner_open();
s32 gui_context_select(s32);
s32 gui_context_current();

/* Switches to GUI context 0 and back, then calls `mission_banner_open`. */
void ui_mission_banner_mode_open(void) {
    s32 saved_context;

    saved_context = gui_context_current();
    gui_context_select(0);
    gui_context_select(saved_context);
    mission_banner_open();
}
