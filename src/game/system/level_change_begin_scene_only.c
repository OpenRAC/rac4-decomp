/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 transition_scene_load(s32, s32);
s32 level_change_set_has_scene(s32);

/* Level change routine that loads the scene chunk and sets a byte flag to 1. */
s32 level_change_begin_scene_only(void) {
    transition_scene_load(0, 0);
    level_change_set_has_scene(1);
    return 1;
}
