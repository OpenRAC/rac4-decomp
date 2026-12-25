#include "common.h"

// Return the byte at pvar+0x0, or 10 when the moby has no pvar.

typedef struct Type2 {
    u8 f0;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Returns the first byte of the moby's pvars, probably its team, or 10 when the moby has no
   pvars. */
s32 func_L41_003E2B20(Type1 *moby) {
    Type2 *pvars = moby->fAC;
    s32 team = 10;

    if (pvars != 0) {
        team = pvars->f0;
    }
    return team;
}
