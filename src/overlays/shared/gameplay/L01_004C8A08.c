#include "common.h"

// Decrement the pvar counter +0x4 (not below 0) while +0x8 is set.

typedef struct Type2 {
    s32 limit;
    s32 count;
    u8 enabled;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

/* Takes one from the counter, not below zero, while its enable byte is set. */
void func_L01_004C8A08(Type1 *moby) {
    Type2 *vars = moby->vars;
    s32 count;

    if (vars->enabled != 0) {
        count = vars->count - 1;
        if (count < 0) {
            count = 0;
        }
        vars->count = count;
    }
}
