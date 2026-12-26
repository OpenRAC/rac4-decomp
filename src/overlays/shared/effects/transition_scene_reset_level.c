#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void transition_scene_free_mobys();                                  /* extern */
void particle_list_reset();                                  /* extern */

/* Empties the particle list and destroys the mobys of the transition scene. */
void transition_scene_reset_level(void) {
    particle_list_reset();
    transition_scene_free_mobys();
}
