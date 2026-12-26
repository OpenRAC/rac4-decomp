/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_overlays_forget(s32, s32);
s32 hud_health_release_ui();
s32 gui_context_current();

/* Releases the health HUD widgets and clears the player's HUD bit 2. */
void hud_health_close(s32 screen) {
    hud_health_release_ui();
    ui_overlays_forget(gui_context_current(), 2);
}
