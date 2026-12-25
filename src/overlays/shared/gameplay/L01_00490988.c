#include "common.h"

// True when pvar+0x6C and +0x70 are valid (not negative) and +0x84 is not positive.

typedef struct Type2 {
    char _p0[0x6C];
    s32 goal;
    s32 seconds;
    char _p74[0x84 - 0x74];
    s32 timer;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Returns 1 when the objective has both a goal and a time limit and its timer has run out. */
s32 func_L01_00490988(Type1 *moby) {
    Type2 *pvars = moby->fAC;

    if (pvars->goal >= 0 && pvars->seconds >= 0 && pvars->timer <= 0) {
        return 1;
    }
    return 0;
}
