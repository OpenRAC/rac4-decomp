#include "common.h"
#include "names/game.h"

void transition_scene_free_mobys();                                  /* extern */
void func_004F5008();                                  /* extern */

/* Empties the particle list and destroys the mobys of the transition scene. */
void func_L00_00688638(void) {
    func_004F5008();
    transition_scene_free_mobys();
}
