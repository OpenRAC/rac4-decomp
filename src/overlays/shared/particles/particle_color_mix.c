#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void color_mix();                                  /* extern */

/* Passes its arguments straight on to `color_mix`. */
void particle_color_mix(void) {
    color_mix();
}
