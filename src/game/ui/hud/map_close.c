/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_player_remove_flags(s32, s32);
s32 ui_overlays_forget(s32, s32);
s32 map_release_ui();
s32 gui_context_current();

/* Releases the map widgets, frees lock 0x18 and clears the player's HUD bit 0x10. */
void map_close(s32 screen) {
    s32 player;

    player = gui_context_current();
    map_release_ui();
    ui_player_remove_flags(player, 0x18);
    ui_overlays_forget(player, 0x10);
}
