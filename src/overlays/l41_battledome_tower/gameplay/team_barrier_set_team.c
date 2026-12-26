#include "common.h"
#include "names/levels.h"
/* Stores a team number in the pvars of a team barrier moby, when it has pvars. */
void team_barrier_set_team(void *moby, s32 team) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    if (vars != NULL) {
        (*(s32 *)((u8 *)(vars) + 0x1C)) = team;
    }
}
