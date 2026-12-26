#include "common.h"
#include "names/levels.h"

// True when pvar+0x70 is not negative and pvar+0x7C is not positive and +0x80 is positive.

typedef struct Type2 {
    char _p0[0x70];
    s32 f70;
    char _p74[0x7C - 0x74];
    s32 f7C;
    s32 f80;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Returns 1 when pvars+0x70 is not negative, pvars+0x7C is not positive and pvars+0x80 is
   positive. */
s32 capture_area_objective_is_complete(Type1 *moby) {
    Type2 *vars = moby->fAC;

    if (vars->f70 >= 0 && vars->f7C <= 0 && vars->f80 > 0) {
        return 1;
    }
    return 0;
}
