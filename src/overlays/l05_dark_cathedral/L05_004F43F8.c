#include "common.h"

// True when the pvar's +0x11 equals 1.

typedef struct Type2 {
    char _p0[0x11];
    u8 f16;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

/* Returns whether the byte at +0x11 of the moby's private data is 1. */
s32 func_L05_004F43F8(Type1 *moby) {
    return moby->vars->f16 == 1;
}
