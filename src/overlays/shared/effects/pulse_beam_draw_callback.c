#include "common.h"
#include "names/levels.h"

// Calls `pulse_beam_draw` with the moby and the first 16 bytes of its pvar.

typedef int u128 __attribute__((mode(TI)));

typedef struct Type1 {
    char _p0[0xAC];
    u128 *pvars;
} Type1;

extern void pulse_beam_draw(Type1 *arg0, u128 arg1);

void pulse_beam_draw_callback(Type1 *moby) {
    pulse_beam_draw(moby, *moby->pvars);
}
