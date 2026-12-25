#include "common.h"
#include "names/resident_data.h"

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

extern Type1 memcard_state;

/* Queues a request of arg1 bytes (at least 0x10000) for the current entry; returns whether state 0x24 is set. */
s32 func_L00_005DA4C0(s32 arg0, u32 arg1) {
    s32 cur = memcard_state.f1B0;

    if (cur == -1 || (u32)((memcard_state.f0[0].fC << 10) + 0x10000) < arg1) {
        return 0;
    }
    if (memcard_state.f1C4 < 3 && memcard_state.f1CC < 0) {
        memcard_state.f1DC = arg0;
        if (arg1 < 0x10000) {
            memcard_state.f0[cur].f24 = 0x10000;
        } else {
            memcard_state.f0[cur].f24 = arg1;
        }
        if (memcard_state.f1CC < 0) {
            memcard_state.f1CC = 0x24;
            memcard_state.f1D0 = memcard_state.f1B0;
        }
    }
    return memcard_state.f1CC == 0x24;
}
