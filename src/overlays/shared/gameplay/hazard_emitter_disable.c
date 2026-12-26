#include "common.h"
#include "names/levels.h"

// When pvar+0x5AA is clear, set it and send event 3.

typedef struct HazardEmitterVars {
    char _p0[0x5AA];
    u8 disabled;
} HazardEmitterVars;

typedef struct Moby {
    char _p0[0xAC];
    HazardEmitterVars *pvars;
} Moby;

extern void moby_set_state_level(Moby *arg0, s32 arg1, s32 arg2);

/* Disables the emitter once: sets the flag at pvars+0x5AA and enters state 3, where it
   collapses. */
void hazard_emitter_disable(Moby *moby) {
    HazardEmitterVars *vars = moby->pvars;

    if (vars->disabled == 0) {
        vars->disabled = 1;
        moby_set_state_level(moby, 3, -1);
    }
}
