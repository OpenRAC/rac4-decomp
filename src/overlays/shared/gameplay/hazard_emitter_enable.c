#include "common.h"
#include "names/levels.h"

// When pvar+0x5AA is set, clear it and send event 1.

typedef struct HazardEmitterVars {
    char _p0[0x5AA];
    u8 disabled;
} HazardEmitterVars;

typedef struct Moby {
    char _p0[0xAC];
    HazardEmitterVars *pvars;
} Moby;

extern void moby_set_state_level(Moby *arg0, s32 arg1, s32 arg2);

/* Re-enables a disabled emitter: clears the flag at pvars+0x5AA and returns it to state 1. */
void hazard_emitter_enable(Moby *moby) {
    HazardEmitterVars *vars = moby->pvars;

    if (vars->disabled != 0) {
        vars->disabled = 0;
        moby_set_state_level(moby, 1, -1);
    }
}
