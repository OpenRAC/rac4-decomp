#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void moby_compute_anim_time();                                  /* extern */

/* Passes its arguments straight on to `moby_compute_anim_time`. */
void moby_compute_anim_time_level(void) {
    moby_compute_anim_time();
}
