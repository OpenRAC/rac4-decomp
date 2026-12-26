#include "common.h"
#include "names/levels.h"

// Outside state 8, store arg1 at pvar+0x342; in states 9-11 with pvar+0x48B set, send event 6, 4 or 1.

typedef struct ExploderVars {
    char _p0[0x33C];
    s32 f33C;
    char _p340[0x342 - 0x340];
    u8 f342;
    char _p343[0x460 - 0x343];
    u8 f460;
    char _p461[0x470 - 0x461];
    s32 spline_index;
    char _p474[0x48B - 0x474];
    u8 f48B;
} ExploderVars;

typedef struct ExploderMoby {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    ExploderVars *vars;
} ExploderMoby;

extern void moby_set_state_level(ExploderMoby *arg0, s32 arg1, s32 arg2);

/* Outside state 8, stores the value at pvar 0x342; in states 9 to 11 with pvar 0x48B set, sets
   state 6, 4 or 1. */
void func_L01_004C3980(ExploderMoby *moby, s32 value) {
    ExploderVars *pvars = moby->vars;

    if (moby->state != 8) {
        pvars->f342 = value;
        if (pvars->f48B != 0 && (u32)(moby->state - 9) < 3) {
            pvars->f33C = 3;
            if (moby->state == 9 || moby->state == 11) {
                moby_set_state_level(moby, 6, -1);
            } else if (pvars->f460 != 0 && pvars->spline_index != -1) {
                moby_set_state_level(moby, 4, -1);
            } else {
                moby_set_state_level(moby, 1, -1);
            }
        }
    }
}
