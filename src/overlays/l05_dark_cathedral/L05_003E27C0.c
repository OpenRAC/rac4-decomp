#include "common.h"

// True when the pvar's +0xE equals 1.

typedef struct ChargeNodeVars {
    char _p0[0xE];
    u8 flag;
} ChargeNodeVars;

typedef struct ChargeNodeMoby {
    char _p0[0xAC];
    ChargeNodeVars *vars;
} ChargeNodeMoby;

/* Returns 1 when the flag byte at +0xE of the moby's private data is 1. */
s32 func_L05_003E27C0(ChargeNodeMoby *moby) {
    return moby->vars->flag == 1;
}
