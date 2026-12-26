/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 emitter_exhaust_queue_draw(s32);

/* Calls `emitter_exhaust_queue_draw` with 1. */
void transition_exhaust_moby_update(void) {
    emitter_exhaust_queue_draw(1);
}
