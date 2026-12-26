#include "common.h"
#include "names/game.h"
#include "names/levels.h"

f32 moby_compute_anim_time();                                  /* extern */

/* Passes its arguments straight on to `moby_compute_anim_time`. */
f32 moby_compute_anim_time_level(void) {
    return moby_compute_anim_time();
}
