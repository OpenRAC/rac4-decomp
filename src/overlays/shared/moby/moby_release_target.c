#include "common.h"
#include "names/levels.h"

// If the pvar's +0x9C equals arg1, clears it, calls `moby_set_state_level`(moby, 1, -1) and returns 1.

typedef struct HolderVars {
    char _p0[0x9C];
    s32 target;
} HolderVars;

typedef struct MobyView {
    char _p0[0xAC];
    HolderVars *vars;
} MobyView;

extern void moby_set_state_level(MobyView *arg0, s32 arg1, s32 arg2);

/* If the given target is the one the moby holds, drops it, puts the moby back in state 1 and
   returns 1; otherwise returns 0. */
s32 moby_release_target(MobyView *moby, s32 target) {
    HolderVars *vars = moby->vars;

    if (vars->target != target) {
        return 0;
    }
    vars->target = 0;
    moby_set_state_level(moby, 1, -1);
    return 1;
}
