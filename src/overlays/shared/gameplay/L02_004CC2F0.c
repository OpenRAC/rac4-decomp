#include "common.h"

typedef struct Inner {
    char pad0[0x88];
    u8 required_left;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *inner;
} Outer;

/* Returns true when the course has no required checkpoints left. */
s32 func_L02_004CC2F0(Outer *moby) {
    return moby->inner->required_left == 0;
}
