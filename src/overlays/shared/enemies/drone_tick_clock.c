#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0x6A];
    u16 clock;
};
/* Update the observed field through the documented pointer offsets. */

/* Advances the moby's 16-bit clock at +0x6A by one. */
void drone_tick_clock(Moby *moby) {
    moby->clock = (u16) (moby->clock + 1);
}
