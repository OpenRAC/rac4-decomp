#include "common.h"
#include "names/levels.h"

// True when the pvar's +0x16 equals 1.

typedef struct Type2 {
    char _p0[0x16];
    u8 want_off;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

/* True when the barrier has been asked to turn off. */
s32 fading_barrier_is_turned_off(Type1 *moby) {
    return moby->pvars->want_off == 1;
}
