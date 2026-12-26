#include "common.h"
#include "names/levels.h"

// Forward event arg1 to `moby_set_state_level`, turning event 1 into 2 while pvar+0x90 is set.

typedef struct ThrownChargeVars {
    char _p0[0x90];
    s32 f90;
} ThrownChargeVars;

typedef struct ThrownChargeMoby {
    char _p0[0xAC];
    ThrownChargeVars *vars;
} ThrownChargeMoby;

extern void moby_set_state_level(ThrownChargeMoby *arg0, s32 arg1, s32 arg2);

void thrown_charge_set_state(ThrownChargeMoby *moby, s32 new_state) {
    if (moby->vars->f90 != 0 && new_state == 1) {
        moby_set_state_level(moby, 2, -1);
    } else {
        moby_set_state_level(moby, new_state, -1);
    }
}
