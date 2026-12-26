#include "common.h"
#include "names/levels.h"

// True when pvar+0x140 is set, or pvar+0x144 is set to something other than hero.

typedef struct Type2 {
    char _p0[0x140];
    s32 occupant;
    s32 claimant;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

/* Returns 1 when the turret is occupied, or claimed by a hero other than the given one. */
s32 turret_is_taken_for(Type1 *moby, s32 hero) {
    Type2 *vars = moby->pvars;
    s32 result = 0;

    if (vars->occupant != 0 || (vars->claimant != 0 && vars->claimant != hero)) {
        result = 1;
    }
    return result;
}
