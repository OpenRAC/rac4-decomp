#include "common.h"
#include "names/levels.h"

// Copy pvar+0x54 (when at least 2) and pvar+0x58 (as a float, when set) into params.

typedef struct Type3 {
    s32 f0;
    char _p4[0x18 - 0x4];
    f32 f18;
} Type3;

typedef struct RigVars {
    char _p0[0x54];
    s32 f54;
    u8 f58;
} RigVars;

typedef struct MobyView {
    char _p0[0xAC];
    RigVars *pvars;
} MobyView;

/* Overrides two fields of a parameter block with the moby's own settings: the word at pvars
   +0x54 when at least 2, and the byte at +0x58 as a float when set. */
void rig_apply_moby_params(MobyView *moby, Type3 *params) {
    RigVars *pvars = moby->pvars;

    if (pvars->f54 >= 2) {
        params->f0 = pvars->f54;
    }
    if (pvars->f58 != 0) {
        params->f18 = pvars->f58;
    }
}
