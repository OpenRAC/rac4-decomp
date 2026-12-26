/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 transition_scene_free_mobys();
s32 particle_list_reset();

/* Resets the particle list and frees the transition scene's objects. */
void transition_scene_clear(void) {
    particle_list_reset();
    transition_scene_free_mobys();
}
