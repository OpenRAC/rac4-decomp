#include "common.h"
#include "names/levels.h"

typedef struct ShotMoby ShotMoby;
typedef struct ShotSkipVars ShotSkipVars;
struct ShotSkipVars {
    char _p0[0x44];
    s32 skip;
};
struct ShotMoby {
    char _p0[0xAC];
    ShotSkipVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets the moby at vars +0x44 of a shot, the one whose hit does not count. */
void shot_set_skip_moby(ShotMoby *shot, s32 skip_moby) {
    shot->fAC->skip = skip_moby;
}
