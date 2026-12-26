#include "common.h"
#include "names/levels.h"

typedef struct ShotMoby ShotMoby;
typedef struct ShotFlagVars ShotFlagVars;
struct ShotFlagVars {
    char _p0[0x28];
    s32 flags;
};
struct ShotMoby {
    char _p0[0xAC];
    ShotFlagVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets the damage flags of a shot. */
void shot_set_flags(ShotMoby *shot, s32 flags) {
    shot->fAC->flags = flags;
}
