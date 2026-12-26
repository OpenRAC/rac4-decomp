#include "common.h"
#include "names/levels.h"

// Calls `beam_draw_flickering` with the moby and the first 16 bytes of its pvar.

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby {
    char _p0[0xAC];
    u128 *vars;
} Moby;

extern void beam_draw_flickering(Moby *arg0, u128 arg1);

/* Calls the beam drawing routine with the moby and the first 16 bytes of its pvars. */
void beam_draw_flickering_from_pvars(Moby *moby) {
    beam_draw_flickering(moby, *moby->vars);
}
