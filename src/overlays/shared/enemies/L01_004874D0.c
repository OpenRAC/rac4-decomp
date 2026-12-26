#include "common.h"
#include "names/levels.h"

// Store arg1 at pvar+0x1A2; in states 7-9 with pvar+0x283 set, send event 5 (states 7, 9) or 1.

typedef struct GunTurretKnockdownVars {
    char _p0[0x19C];
    s32 f19C;
    char _p1A0[0x1A2 - 0x1A0];
    u8 f1A2;
    char _p1A3[0x283 - 0x1A3];
    u8 f283;
} GunTurretKnockdownVars;

typedef struct GunTurretKnockdownMoby {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    GunTurretKnockdownVars *vars;
} GunTurretKnockdownMoby;

extern void moby_set_state_level(GunTurretKnockdownMoby *arg0, s32 arg1, s32 arg2);

/* Stores a byte in the pvars; if the pvar flag at +0x283 is set and the state is 7 to 9, sets
   the value at +0x19C to 3 and goes to state 5 (from 7 or 9) or state 1. */
void func_L01_004874D0(GunTurretKnockdownMoby *moby, u8 value) {
    GunTurretKnockdownVars *vars = moby->vars;

    vars->f1A2 = value;
    if (vars->f283 != 0 && (u32)(moby->state - 7) < 3) {
        vars->f19C = 3;
        if (moby->state == 7 || moby->state == 9) {
            moby_set_state_level(moby, 5, -1);
        } else {
            moby_set_state_level(moby, 1, -1);
        }
    }
}
