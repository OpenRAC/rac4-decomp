#include "common.h"
#include "names/levels.h"

// Set pvar+0x0 to team when it changes, and copy it to +0x10/+0x12 of the linked moby's pvar.

typedef struct TeamNodeLinkedPvars {
    char _p0[0x10];
    s16 f10;
    s16 f12;
} TeamNodeLinkedPvars;

typedef struct Type3 {
    char _p0[0xAC];
    TeamNodeLinkedPvars *pvars;
} Type3;

typedef struct TeamNodePvars {
    u8 f0;
    char _p1[0x10 - 0x1];
    Type3 *linked_moby;
} TeamNodePvars;

typedef struct Moby {
    char _p0[0xAC];
    TeamNodePvars *pvars;
} Moby;

/* Stores a new value, probably a team, in the moby's pvars and, when it changed, copies it to
   the two halfwords at +0x10 and +0x12 of the linked moby's pvars. */
void team_node_set_team(Moby *moby, s32 team) {
    TeamNodePvars *pvars = moby->pvars;
    TeamNodeLinkedPvars *linked_pvars;

    if (pvars != 0 && pvars->f0 != team) {
        pvars->f0 = team;
        if (pvars->linked_moby != 0) {
            linked_pvars = pvars->linked_moby->pvars;
            if (linked_pvars != 0) {
                linked_pvars->f12 = team;
                linked_pvars->f10 = team;
            }
        }
    }
}
