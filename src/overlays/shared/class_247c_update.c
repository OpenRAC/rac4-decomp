#include "common.h"
#include "names/levels.h"

// In state 0, set pvar+0xC and send event 1.

typedef struct PathAreaVars {
    char _p0[0xC];
    u8 is_active;
} PathAreaVars;

typedef struct Type1 {
    char _p0[0x20];
    u8 f20;
    char _p21[0xAC - 0x21];
    PathAreaVars *fAC;
} Type1;

extern void moby_set_state_level(Type1 *arg0, s32 arg1, s32 arg2);

/* In state 0, sets the pvar flag at +0xC and moves the moby to state 1. */
void class_247c_update(Type1 *moby) {
    PathAreaVars *pvars = moby->fAC;

    if (moby->f20 == 0) {
        pvars->is_active = 1;
        moby_set_state_level(moby, 1, -1);
    }
}
