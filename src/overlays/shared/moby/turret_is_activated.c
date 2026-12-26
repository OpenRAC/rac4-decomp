#include "common.h"
#include "names/levels.h"

// True when pvar+0x14E equals 1.

typedef struct Type2 {
    char _p0[0x14E];
    s16 is_activated;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

/* Returns 1 when the halfword at +0x14E of the moby's vars is 1. */
s32 turret_is_activated(Type1 *moby) {
    return moby->pvars->is_activated == 1;
}
