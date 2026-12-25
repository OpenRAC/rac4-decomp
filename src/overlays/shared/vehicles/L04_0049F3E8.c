#include "common.h"

typedef struct Inner {
    char pad0[0x2D5];
    u8 f5AA;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *vars;
} Outer;

/* Returns true when the byte at +0x2D5 of the moby's private data is zero. */
s32 func_L04_0049F3E8(Outer *moby) {
    return moby->vars->f5AA == 0;
}
