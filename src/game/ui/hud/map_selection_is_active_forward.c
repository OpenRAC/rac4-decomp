/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 map_selection_is_active();

/* Calls `map_selection_is_active` and does nothing else. */
void map_selection_is_active_forward(void) {
    map_selection_is_active();
}
