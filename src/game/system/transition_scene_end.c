#include "common.h"
#include "names/game.h"

extern s16 D_001DFC4C[];
#define D_001DFC4C (D_001DFC4C[0])
extern void transition_scene_free_mobys(void);
extern void particle_list_reset(void);
extern void transition_scene_install_particle_updates(void);

/* Resets the particle list, frees the scene objects and sets a flag to 1. */
void transition_scene_end(void) {
    particle_list_reset();
    transition_scene_free_mobys();
    transition_scene_install_particle_updates();
    D_001DFC4C = 1;
}
