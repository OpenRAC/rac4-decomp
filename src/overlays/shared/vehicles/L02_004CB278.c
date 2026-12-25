#include "common.h"

typedef struct Inner {
    char pad0[0x20E];
    u8 f5AA;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *inner;
} Outer;

/* Returns true when the byte at +0x20E of the moby's pvars is zero. */
s32 func_L02_004CB278(Outer *moby) {
    return moby->inner->f5AA == 0;
}
