#include "common.h"
#include "names/game.h"
#include "names/levels.h"

u32 color_mix();                                  /* extern */

/* Passes its arguments straight on to `color_mix`. */
u32 particle_color_mix(void) {
    return color_mix();
}
