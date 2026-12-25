#include "common.h"

// True when pvar+0x94 equals 1.

typedef struct Type2 {
    char _p0[0x94];
    s32 close_requested;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Returns true when the door's request word at pvars +0x94 is 1, which asks it to close. */
s32 func_L04_00486AE0(Type1 *moby) {
    return moby->fAC->close_requested == 1;
}
