#include "common.h"

typedef struct S4469E8_A {
    u8 pad0[0x22];
    s16 unk22;
    s16 unk24;
} S4469E8_A;

typedef struct S4469E8_Item {
    u8 pad0[4];
    s32 unk4;
    s32 unk8;
    u8 padC[0x40];
} S4469E8_Item;

typedef struct S4469E8_B {
    S4469E8_Item items[0x40];
    s32 count;
} S4469E8_B;

extern S4469E8_A D_00235940;
extern S4469E8_B D_00235CD8;

s32 func_004469E8(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 idx;
    s32 val;

    *arg1 = D_00235940.unk22;
    val = D_00235940.unk24 + arg0;
    *arg2 = val;
    idx = *arg1;
    if (idx >= 0 && idx < D_00235CD8.count) {
        return D_00235CD8.items[idx].unk4 + val <= D_00235CD8.items[idx].unk8;
    }
    return 0;
}
