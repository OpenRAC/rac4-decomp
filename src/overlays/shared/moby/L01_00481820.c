#include "common.h"

// If the pvar's +0x9C equals arg1, clears it, calls func_L01_00591BD8(moby, 1, -1) and returns 1.

typedef struct Type2 {
    char _p0[0x9C];
    s32 target;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

extern void func_L01_00591BD8(Type1 *arg0, s32 arg1, s32 arg2);

/* If the given target is the one the moby holds, drops it, puts the moby back in state 1 and
   returns 1; otherwise returns 0. */
s32 func_L01_00481820(Type1 *moby, s32 target) {
    Type2 *vars = moby->vars;

    if (vars->target != target) {
        return 0;
    }
    vars->target = 0;
    func_L01_00591BD8(moby, 1, -1);
    return 1;
}
