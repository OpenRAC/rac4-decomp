#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void moby_update_bounds(void *);

/* Updates the moby and leaves the float at +0x0C (probably its bounding radius) at x * 1536 if x
   is positive, else at its old value. */
void moby_update_with_bound_radius(void *moby, f32 radius) {
    if (radius > 0.0f) {
        radius = radius * 1024.0f * 1.5f;
    } else {
        radius = *(f32 *)((u8 *)moby + 0xC);
    }
    moby_update_bounds(moby);
    *(f32 *)((u8 *)moby + 0xC) = radius;
}
