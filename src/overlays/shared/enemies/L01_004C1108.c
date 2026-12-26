#include "common.h"
#include "names/levels.h"

// Store arg1 at pvar+0x342; in states 14-17 with pvar+0x48B set, send event 0x12, 0xC, 8 or 1.

typedef struct TrooperVars {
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
} TrooperVars;

typedef struct TrooperMoby {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    TrooperVars *vars;
} TrooperMoby;

extern void moby_set_state_level(TrooperMoby *arg0, s32 arg1, s32 arg2);

/* Stores the value at pvar 0x342; in states 14 to 17 with pvar 0x48B set, picks the next state
   from the current one and the pvars. */
void func_L01_004C1108(TrooperMoby *moby, u8 value) {
    TrooperVars *pvars = moby->vars;

    pvars->f342 = value;
    if (pvars->f48B != 0 && (u32)(moby->state - 14) < 4) {
        pvars->f33C = 3;
        if (moby->state == 17) {
            moby_set_state_level(moby, 0x12, -1);
        } else if (moby->state == 14 || moby->state == 16) {
            moby_set_state_level(moby, 0xC, -1);
        } else if (pvars->f460 != 0 && pvars->spline_index != -1) {
            moby_set_state_level(moby, 8, -1);
        } else {
            moby_set_state_level(moby, 1, -1);
        }
    }
}
