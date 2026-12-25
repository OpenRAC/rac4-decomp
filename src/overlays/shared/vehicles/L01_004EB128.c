#include "common.h"

typedef struct Inner {
    char pad0[0x2E0];
    char *f2E0;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *inner;
} Outer;

/* Returns the address of the vector at +0x250 of the vehicle state, probably its velocity. */
void *func_L01_004EB128(Outer *moby) {
    return moby->inner->f2E0 + 0x250;
}
