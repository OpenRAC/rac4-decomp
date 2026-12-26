#include "common.h"
#include "names/levels.h"

// Set pvar+0xF4 and send event 2.

typedef struct StationTargetVars {
    char _p0[0xF4];
    u8 active;
} StationTargetVars;

typedef struct Moby {
    char _p0[0xAC];
    StationTargetVars *pvars;
} Moby;

extern void moby_set_state_level(Moby *arg0, s32 arg1, s32 arg2);

/* Activates the target: sets the flag at pvars+0xF4 and enters state 2. */
void station_target_activate(Moby *moby) {
    moby->pvars->active = 1;
    moby_set_state_level(moby, 2, -1);
}
