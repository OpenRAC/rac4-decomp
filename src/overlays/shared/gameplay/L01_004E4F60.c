#include "common.h"

// Reset pvar+0x80 and +0x88 to 0 and pvar+0x86 to -1.

typedef struct Type2 {
    char _p0[0x80];
    s32 callbacks;
    char _p84[0x86 - 0x84];
    s16 selected;
    s16 f88;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Forgets the chosen slot: sets the selected index to -1 and clears the callback table and last
   result. */
void func_L01_004E4F60(Type1 *moby) {
    Type2 *vars = moby->fAC;

    vars->selected = -1;
    vars->f88 = 0;
    vars->callbacks = 0;
}
