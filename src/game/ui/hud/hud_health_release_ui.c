/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_release_page_root(s32);

/* Releases UI root 8, the health HUD. */
void hud_health_release_ui(void) {
    gui_release_page_root(0x8);
}
