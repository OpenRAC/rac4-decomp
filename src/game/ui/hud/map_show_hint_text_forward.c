/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 map_show_hint_text();

/* Calls `map_show_hint_text` and does nothing else. */
void map_show_hint_text_forward(void) {
    map_show_hint_text();
}
