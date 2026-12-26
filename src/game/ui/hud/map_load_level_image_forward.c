/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 map_load_level_image();

/* Calls `map_load_level_image` and does nothing else. */
void map_load_level_image_forward(void) {
    map_load_level_image();
}
