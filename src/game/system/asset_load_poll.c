/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 asset_load_start_next();

/* Starts the next queued asset read. */
void asset_load_poll(void) {
    asset_load_start_next();
}
