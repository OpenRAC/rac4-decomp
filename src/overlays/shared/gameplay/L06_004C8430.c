#include "common.h"

// Add 600 to pvar+0x90.

typedef struct Type2 {
    char _p0[0x90];
    u16 double_points_time;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Adds 600 frames (ten seconds) to the double-points timer. */
void func_L06_004C8430(Type1 *moby) {
    Type2 *vars = moby->fAC;

    vars->double_points_time += 600;
}
