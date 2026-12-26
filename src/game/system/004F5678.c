/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 transition_scene_load(s32, s32);
s32 func_004F5420(s32);

/* Level change routine that loads the scene chunk and sets a byte flag to 1. */
s32 func_004F5678(void) {
    transition_scene_load(0, 0);
    func_004F5420(1);
    return 1;
}
