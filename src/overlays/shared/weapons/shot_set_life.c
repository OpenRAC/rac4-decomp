#include "common.h"
#include "names/levels.h"

typedef struct ShotMoby ShotMoby;
typedef struct ShotLifeVars ShotLifeVars;
struct ShotLifeVars {
    char _p0[0x48];
    s16 life;
};
struct ShotMoby {
    char _p0[0xAC];
    ShotLifeVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets how many frames a shot has left. */
void shot_set_life(ShotMoby *shot, s16 life) {
    shot->fAC->life = life;
}
