#include "common.h"
#include "names/levels.h"

// Return the byte at pvar+0x0, or 10 when the moby has no pvar.

typedef struct TeamNodePvars {
    u8 f0;
} TeamNodePvars;

typedef struct Moby {
    char _p0[0xAC];
    TeamNodePvars *pvars;
} Moby;

/* Returns the first byte of the moby's pvars, probably its team, or 10 when the moby has no
   pvars. */
s32 team_node_get_team(Moby *moby) {
    TeamNodePvars *pvars = moby->pvars;
    s32 team = 10;

    if (pvars != 0) {
        team = pvars->f0;
    }
    return team;
}
