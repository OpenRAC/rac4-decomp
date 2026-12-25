#include "common.h"

// True when pvar+0x140 is set, or pvar+0x144 is set to something other than hero.

typedef struct Type2 {
    char _p0[0x140];
    s32 f140;
    s32 f144;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Returns 1 when the turret is occupied, or claimed by a hero other than the given one. */
s32 func_L05_004DF500(Type1 *moby, s32 hero) {
    Type2 *vars = moby->fAC;
    s32 result = 0;

    if (vars->f140 != 0 || (vars->f144 != 0 && vars->f144 != hero)) {
        result = 1;
    }
    return result;
}
