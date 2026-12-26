/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hud_multiplier_set();

/* Calls `hud_multiplier_set` and does nothing else. */
void hud_multiplier_set_forward(void) {
    hud_multiplier_set();
}
