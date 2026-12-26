#include "common.h"
#include "names/levels.h"

// Calls `fading_barrier_init` when the moby's state (+0x20) is 0, then sets pvar+0x16 to 1.

typedef struct Type2 {
    char _p0[0x16];
    u8 want_off;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    Type2 *pvars;
} Type1;

extern void fading_barrier_init(Type1 *arg0);

/* Asks the barrier to turn off, setting it up first if it has not run yet. */
void fading_barrier_turn_off(Type1 *moby) {
    Type2 *vars = moby->pvars;

    if (moby->state == 0) {
        fading_barrier_init(moby);
    }
    vars->want_off = 1;
}
