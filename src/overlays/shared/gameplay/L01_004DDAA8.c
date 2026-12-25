#include "common.h"

typedef struct Inner {
    char pad0[0x5AA];
    u8 f5AA;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *inner;
} Outer;

/* Returns whether the byte at pvars+0x5AA is clear, that is the emitter is not disabled. */
s32 func_L01_004DDAA8(Outer *moby) {
    return moby->inner->f5AA == 0;
}
