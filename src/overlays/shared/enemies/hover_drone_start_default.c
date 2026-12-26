#include "common.h"
#include "names/levels.h"

// Reset pvar+0x5E4 to 60 and +0x5EA to -1, then send event 6 (pvar+0x60D set) or 0x17.

typedef struct DroneStartVars {
    char _p0[0x5E4];
    s16 f5E4;
    char _p5E6[0x5EA - 0x5E6];
    s16 attack;
    char _p5EC[0x60D - 0x5EC];
    u8 f60D;
} DroneStartVars;

typedef struct DroneStartMoby {
    char _p0[0xAC];
    DroneStartVars *vars;
} DroneStartMoby;

extern void moby_set_state_level(DroneStartMoby *arg0, s32 arg1, s32 arg2);

void hover_drone_start_default(DroneStartMoby *moby) {
    DroneStartVars *vars = moby->vars;

    vars->f5E4 = 60;
    vars->attack = -1;
    if (vars->f60D != 0) {
        moby_set_state_level(moby, 6, -1);
    } else {
        moby_set_state_level(moby, 0x17, -1);
    }
}
