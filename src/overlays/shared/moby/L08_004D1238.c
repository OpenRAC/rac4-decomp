#include "common.h"

// Decrement the counter +0x1F4 of entry index (0x1E0 bytes each) of the pvar table.

typedef struct Type2 {
    char _p0[0x1F4];
    s32 f1F4;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

/* Decrements the counter at +0x1F4 of the given 0x1E0-byte entry in the moby's private data. */
void func_L08_004D1238(Type1 *moby, s32 index) {
    Type2 *e = (Type2 *)((u8 *)moby->pvars + index * 0x1E0);

    e->f1F4--;
}
