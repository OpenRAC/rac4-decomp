#include "common.h"

// Reset +0x98 of the moby at pvar+0x30 to the value +0x10 of its class.

typedef struct Type3 {
    char _p0[0x10];
    s32 f10;
} Type3;

typedef struct Type1 {
    char _p0[0x24];
    Type3 *f24;
    char _p28[0x98 - 0x28];
    s32 f98;
    char _p9C[0xAC - 0x9C];
    struct Type2 *fAC;
} Type1;

typedef struct Type2 {
    char _p0[0x30];
    Type1 *f30;
} Type2;

/* Restores the collision of the moby held at pvar +0x30 from its class. */
void func_L41_00448BF8(Type1 *moby) {
    Type2 *pvars = moby->fAC;

    if (pvars != 0 && pvars->f30 != 0) {
        pvars->f30->f98 = pvars->f30->f24->f10;
    }
}
