/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 map_selection_cancel();

/* Calls `map_selection_cancel` and does nothing else. */
void map_selection_cancel_forward(void) {
    map_selection_cancel();
}
