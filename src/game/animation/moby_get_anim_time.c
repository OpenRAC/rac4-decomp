/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern f32 moby_compute_anim_time(void *);

/* Returns the current animation time of a moby (passes on the result of its one call). */
void moby_get_anim_time(void *moby) {
    moby_compute_anim_time(moby);
}
