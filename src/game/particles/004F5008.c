#include "common.h"

extern s32 D_002214E4;
extern s32 D_002214E8;

extern s32 D_002214EC;

/* Empties the particle list: no last entry and both counters zero. */
void func_004F5008(void) {
    D_002214E4 = 0;
    D_002214E8 = -1;
    D_002214EC = 0;
}
