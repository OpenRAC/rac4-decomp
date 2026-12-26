/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_overlays_forget(s32, s32);
s32 dpad_hud_release_ui();
s32 gui_context_current();

/* Releases the d-pad panel and clears overlay bit 8 of the current player. */
void dpad_hud_screen_exit(void) {
    dpad_hud_release_ui();
    ui_overlays_forget(gui_context_current(), 8);
}
