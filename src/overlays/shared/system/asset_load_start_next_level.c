#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void asset_load_start_next();                                  /* extern */

/* Starts the next queued asset load through `asset_load_start_next`. */
void asset_load_start_next_level(void) {
    asset_load_start_next();
}
