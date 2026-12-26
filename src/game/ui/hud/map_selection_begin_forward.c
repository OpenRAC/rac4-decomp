/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 map_selection_begin();

/* Calls `map_selection_begin` and does nothing else. */
void map_selection_begin_forward(void) {
    map_selection_begin();
}
