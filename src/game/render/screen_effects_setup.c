/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 screen_effects_init();

/* Calls `screen_effects_init`, which sets up the screen effects. */
void screen_effects_setup(void) {
    screen_effects_init();
}
