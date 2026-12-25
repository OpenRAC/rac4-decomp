#include "common.h"

// Reset flags +0x34 (bits 0x41 off, bit 0x1000 from the class) and +0x98 of the moby and its two linked mobys.

typedef struct Type3 {
    char _p0[0x10];
    s32 f10;
    char _p14[0x44 - 0x14];
    u16 f44;
} Type3;

typedef struct Type1 {
    char _p0[0x24];
    Type3 *f24;
    char _p28[0x34 - 0x28];
    u16 f34;
    char _p36[0x98 - 0x36];
    s32 f98;
    char _p9C[0xAC - 0x9C];
    struct Type2 *fAC;
} Type1;

typedef struct Type2 {
    char _p0[0x18];
    Type1 *f18;
    Type1 *f1C;
} Type2;

/* Restores the visibility flags and collision of the pad and its two display mobys. */
void func_L41_004462C8(Type1 *pad) {
    Type2 *pvars = pad->fAC;

    if (pvars->f18 != 0) {
        pvars->f18->f34 &= 0xFFBE;
        pvars->f18->f34 |= pvars->f18->f24->f44 & 0x1000;
        pvars->f18->f98 = pvars->f18->f24->f10;
    }
    if (pvars->f1C != 0) {
        pvars->f1C->f34 &= 0xFFBE;
        pvars->f1C->f34 |= pvars->f1C->f24->f44 & 0x1000;
        pvars->f1C->f98 = pvars->f1C->f24->f10;
    }
    pad->f34 &= 0xFFBE;
    pad->f34 |= pad->f24->f44 & 0x1000;
    pad->f98 = pad->f24->f10;
}
