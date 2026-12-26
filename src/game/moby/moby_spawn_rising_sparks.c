#include "common.h"
#include "names/game.h"

extern void sparks_spray_from_target(void *, f32, f32);

/* Passes the moby and two values on to `sparks_spray_from_target`. */
void moby_spawn_rising_sparks(void *moby, f32 progress, f32 scale) {
    sparks_spray_from_target(moby, progress, scale);
}
