/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_overlays_forget(s32, s32);
s32 quick_select_release_ui();
s32 gui_context_current();

/* Releases the quick select widgets and clears the player's HUD bit 1. */
void quick_select_close(void) {
    quick_select_release_ui();
    ui_overlays_forget(gui_context_current(), 1);
}
