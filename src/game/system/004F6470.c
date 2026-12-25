/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 transition_scene_free_mobys();
s32 func_004F5008();

/* Resets the particle list and frees the transition scene's objects. */
void func_004F6470(void) {
    func_004F5008();
    transition_scene_free_mobys();
}
