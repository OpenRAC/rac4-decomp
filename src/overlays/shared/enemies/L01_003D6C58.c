#include "common.h"
#include "names/levels.h"

// Store arg1 at pvar+0x342; in states 13-15 with pvar+0x48B set, send event 9, 5 or 1 and return 1.

typedef struct FlyerVars {
    char _p0[0x33C];
    s32 f33C;
    char _p340[0x342 - 0x340];
    u8 look_enabled;
    char _p343[0x460 - 0x343];
    u8 f460;
    char _p461[0x470 - 0x461];
    s32 f470;
    char _p474[0x48B - 0x474];
    u8 f48B;
} FlyerVars;

typedef struct FlyerMoby {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    FlyerVars *vars;
} FlyerMoby;

extern void moby_set_state_level(FlyerMoby *arg0, s32 arg1, s32 arg2);

/* Stores whether the flyer may look around; when its flag at +0x48B is set, moves it out of the states 13 to 15
   into 9, 5 or 1 and returns 1. */
s32 func_L01_003D6C58(FlyerMoby *moby, u8 look_enabled) {
    FlyerVars *pvars = moby->vars;

    pvars->look_enabled = look_enabled;
    if (pvars->f48B != 0 && (u32)(moby->state - 13) < 3) {
        pvars->f33C = 3;
        if (moby->state >= 14 && moby->state <= 15) {
            moby_set_state_level(moby, 9, -1);
        } else if (pvars->f460 != 0 && pvars->f470 != -1) {
            moby_set_state_level(moby, 5, -1);
        } else {
            moby_set_state_level(moby, 1, -1);
        }
        return 1;
    }
    return 0;
}
