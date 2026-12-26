/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_overlays_forget(s32, s32);
s32 hud_counter_release_ui();
s32 gui_context_current();

/* Releases the counter HUD widgets and clears the player's HUD bit 4. */
void hud_counter_close(void) {
    hud_counter_release_ui();
    ui_overlays_forget(gui_context_current(), 4);
}
