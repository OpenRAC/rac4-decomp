#include "common.h"
#include "names/levels.h"

// True when pvar+0x6C and +0x70 are valid (not negative) and +0x84 is not positive.

typedef struct ChallengeObjectiveVars {
    char _p0[0x6C];
    s32 goal;
    s32 seconds;
    char _p74[0x84 - 0x74];
    s32 timer;
} ChallengeObjectiveVars;

typedef struct Moby {
    char _p0[0xAC];
    ChallengeObjectiveVars *fAC;
} Moby;

/* Returns 1 when the objective has both a goal and a time limit and its timer has run out. */
s32 challenge_objective_is_time_up(Moby *moby) {
    ChallengeObjectiveVars *pvars = moby->fAC;

    if (pvars->goal >= 0 && pvars->seconds >= 0 && pvars->timer <= 0) {
        return 1;
    }
    return 0;
}
