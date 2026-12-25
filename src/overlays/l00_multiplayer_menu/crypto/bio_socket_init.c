#include "common.h"
#include "names/levels.h"

// Clear +0xC, +0x14, +0x1C and +0x20.

typedef struct Type1 {
    char _p0[0xC];
    s32 fC;
    char _p10[0x14 - 0x10];
    s32 f14;
    char _p18[0x1C - 0x18];
    s32 f1C;
    s32 f20;
} Type1;

/* Clears the descriptor, state and data fields of a new socket BIO and returns 1. */
s32 bio_socket_init(Type1 *bio) {
    bio->fC = 0;
    bio->f1C = 0;
    bio->f20 = 0;
    bio->f14 = 0;
    return 1;
}
