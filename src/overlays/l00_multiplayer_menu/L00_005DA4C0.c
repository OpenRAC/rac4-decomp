#include "common.h"

typedef struct Type2 {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x14];
    u32 f24;
    u8 pad28[0xAC];
} Type2;

typedef struct Type1 {
    Type2 f0[2];
    u8 pad1A8[0x8];
    s32 f1B0;
    u8 pad1B4[0x10];
    s32 f1C4;
    u8 pad1C8[0x4];
    s32 f1CC;
    s32 f1D0;
    u8 pad1D4[0x8];
    s32 f1DC;
} Type1;

extern Type1 D_00171948;

/* Queues a request of arg1 bytes (at least 0x10000) for the current entry; returns whether state 0x24 is set. */
s32 func_L00_005DA4C0(s32 arg0, u32 arg1) {
    s32 cur = D_00171948.f1B0;

    if (cur == -1 || (u32)((D_00171948.f0[0].fC << 10) + 0x10000) < arg1) {
        return 0;
    }
    if (D_00171948.f1C4 < 3 && D_00171948.f1CC < 0) {
        D_00171948.f1DC = arg0;
        if (arg1 < 0x10000) {
            D_00171948.f0[cur].f24 = 0x10000;
        } else {
            D_00171948.f0[cur].f24 = arg1;
        }
        if (D_00171948.f1CC < 0) {
            D_00171948.f1CC = 0x24;
            D_00171948.f1D0 = D_00171948.f1B0;
        }
    }
    return D_00171948.f1CC == 0x24;
}
