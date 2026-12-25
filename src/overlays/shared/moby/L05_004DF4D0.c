#include "common.h"

// True when pvar+0x140 is clear and pvar+0x144 is unset or equal to hero.

typedef struct Type2 {
    char _p0[0x140];
    s32 occupant;
    s32 claimant;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Returns 1 when nobody occupies the turret and no other hero has claimed it. */
s32 func_L05_004DF4D0(Type1 *moby, s32 hero) {
    Type2 *vars = moby->fAC;
    s32 result = 0;

    if (vars->occupant == 0 && (vars->claimant == 0 || vars->claimant == hero)) {
        result = 1;
    }
    return result;
}
