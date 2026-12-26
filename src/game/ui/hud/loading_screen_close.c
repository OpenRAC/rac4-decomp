/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hud_moby_delete_all();

/* Calls `hud_moby_delete_all`. */
void loading_screen_close(void) {
    hud_moby_delete_all();
}
