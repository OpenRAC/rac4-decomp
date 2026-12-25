#include "common.h"

// True when the pvar counter +0x4 has reached its limit +0x0.

typedef struct Type2 {
    s32 limit;
    s32 count;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

/* Returns whether the count has reached the limit. */
s32 func_L01_004C8AA8(Type1 *moby) {
    Type2 *vars = moby->vars;

    return vars->limit <= vars->count;
}
