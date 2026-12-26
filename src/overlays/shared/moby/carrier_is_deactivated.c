#include "common.h"
#include "names/levels.h"

// True when pvar+0x100 is clear and the moby has +0x69 == 5 or is in state 6.

typedef struct RigVars {
    char _p0[0x100];
    u8 f100;
} RigVars;

typedef struct MobyView {
    char _p0[0x20];
    u8 state;
    char _p21[0x69 - 0x21];
    u8 state_type;
    char _p6A[0xAC - 0x6A];
    RigVars *pvars;
} MobyView;

/* Returns 1 when the pvars byte at +0x100 is clear and the moby is in state 6 or has 5 at +0x69. */
s32 carrier_is_deactivated(MobyView *moby) {
    s32 result = 0;

    if (moby->pvars->f100 == 0) {
        if (moby->state_type == 5 || moby->state == 6) {
            result = 1;
        }
    }
    return result;
}
