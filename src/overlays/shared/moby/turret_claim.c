#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void moby_set_state(void *object, s32 state, s32 animation);

/* Like the claim test, then records the hero as claimant and, unless the state is 6, sets state
   3; returns 1 on success. */
s32 turret_claim(void *moby, s32 hero) {
    s32 claimant;
    void *vars;

    vars = (*(void **)((s8 *)(moby) + (0xAC)));
    if (((*(s32 *)((s8 *)(vars) + (0x140))) == 0) && ((claimant = (*(s32 *)((s8 *)(vars) + (0x144))), (claimant == 0)) || (claimant == hero))) {
        (*(s32 *)((s8 *)(vars) + (0x144))) = hero;
        if ((*(u8 *)((s8 *)(moby) + (0x20))) != 6) {
            moby_set_state(moby, 3, -1);
        }
        return 1;
    }
    return 0;
}
