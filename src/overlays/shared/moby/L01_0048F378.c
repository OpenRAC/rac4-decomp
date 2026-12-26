#include "common.h"
#include "names/levels.h"

// Set pvar flags +0x12B and +0x1D5, clear +0x1D4, then call `moby_set_state_level`(moby, 1, 0).

typedef struct RigVars {
    char _p0[0x12B];
    u8 f12B;
    char _p12C[0x1D4 - 0x12C];
    u8 has_driver;
    u8 is_released;
} RigVars;

typedef struct MobyView {
    char _p0[0xAC];
    RigVars *pvars;
} MobyView;

extern void moby_set_state_level(MobyView *arg0, s32 arg1, s32 arg2);

/* Clears the flag at pvars +0x1D4, sets those at +0x1D5 and +0x12B, and puts the moby in state
   1. */
void func_L01_0048F378(MobyView *moby) {
    RigVars *pvars = moby->pvars;

    pvars->has_driver = 0;
    pvars->is_released = 1;
    pvars->f12B = 1;
    moby_set_state_level(moby, 1, 0);
}
