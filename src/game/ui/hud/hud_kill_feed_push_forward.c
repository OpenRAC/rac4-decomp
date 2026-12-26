/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hud_icon_feed_push();

/* Calls `hud_icon_feed_push` and does nothing else. */
void hud_kill_feed_push_forward(void) {
    hud_icon_feed_push();
}
