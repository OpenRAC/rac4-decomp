#include "common.h"

// True when the pvar's +0x16 equals 1.

typedef struct Type2 {
    char _p0[0x16];
    u8 want_off;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* True when the barrier has been asked to turn off. */
s32 func_L01_00446760(Type1 *moby) {
    return moby->fAC->want_off == 1;
}
