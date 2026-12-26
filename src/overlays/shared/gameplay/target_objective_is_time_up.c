/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x6C];
    s32 time_limit_seconds;
    s32 timer;
} TargetObjectiveVars;

typedef struct {
    u8 pad0[0xAC];
    TargetObjectiveVars *pvars;
} Moby;

/* Returns true when the objective has a time limit and its timer has run out. */
s64 target_objective_is_time_up(Moby *moby) {
    TargetObjectiveVars *pvars = moby->pvars;
    s64 time_up = 0;
    s32 t;

    if (pvars->time_limit_seconds > 0) {
        time_up = (t = pvars->timer <= 0);
    }
    return time_up;
}
