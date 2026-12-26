#include "common.h"
#include "names/levels.h"

// True when pvar+0x78 >= +0x74 and either +0x6C is not positive or +0x70 is positive.

typedef struct TargetObjectiveVars {
    char _p0[0x6C];
    s32 time_limit_seconds;
    s32 timer;
    s32 goal;
    s32 done_count;
} TargetObjectiveVars;

typedef struct TargetObjective {
    char _p0[0xAC];
    TargetObjectiveVars *vars;
} TargetObjective;

/* Returns true when the done count has reached the goal and there is either no time limit or
   time is left. */
s32 target_objective_is_done(TargetObjective *moby) {
    TargetObjectiveVars *pvars = moby->vars;
    s32 done = 0;

    if (pvars->done_count >= pvars->goal) {
        if (pvars->time_limit_seconds <= 0 || pvars->timer > 0) {
            done = 1;
        }
    }
    return done;
}
