#include "common.h"

// True when pvar+0x100 is clear and the moby has +0x69 == 5 or is in state 6.

typedef struct Type2 {
    char _p0[0x100];
    u8 f100;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 f20;
    char _p21[0x69 - 0x21];
    u8 f69;
    char _p6A[0xAC - 0x6A];
    Type2 *fAC;
} Type1;

/* Returns 1 when the pvars byte at +0x100 is clear and the moby is in state 6 or has 5 at +0x69. */
s32 func_L01_0048F340(Type1 *moby) {
    s32 result = 0;

    if (moby->fAC->f100 == 0) {
        if (moby->f69 == 5 || moby->f20 == 6) {
            result = 1;
        }
    }
    return result;
}
