#include "common.h"

// Increment the pvar counter +0x4 while +0x8 is set.

typedef struct Type2 {
    s32 limit;
    s32 count;
    u8 enabled;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

/* Adds one to the counter while its enable byte is set. */
void func_L01_004C89E0(Type1 *moby) {
    Type2 *vars = moby->vars;

    if (vars->enabled != 0) {
        vars->count++;
    }
}
