#include "common.h"
#include "names/pal/levels.h"

// Add 500 to pvar+0x90.

typedef struct ScoreObjectiveVars {
    char _p0[0x90];
    u16 double_points_time;
} ScoreObjectiveVars;

typedef struct Moby {
    char _p0[0xAC];
    ScoreObjectiveVars *pvars;
} Moby;

/* Adds 500 frames (ten seconds) to the double-points timer. */
void score_objective_add_double_points_time(Moby *moby) {
    ScoreObjectiveVars *vars = moby->pvars;

    vars->double_points_time += 500;
}
