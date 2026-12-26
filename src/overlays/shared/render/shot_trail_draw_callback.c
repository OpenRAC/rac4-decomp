#include "common.h"
#include "names/levels.h"

// Calls `shot_trail_draw` with the moby and the first 16 bytes of its pvar.

typedef int u128 __attribute__((mode(TI)));

typedef struct ShotMoby {
    char _p0[0xAC];
    u128 *vars;
} ShotMoby;

extern void shot_trail_draw(ShotMoby *arg0, u128 arg1);

/* Draws the shot's trail; also passes the first quadword of the pvars, which the callee does not
   take. */
void shot_trail_draw_callback(ShotMoby *moby) {
    shot_trail_draw(moby, *moby->vars);
}
