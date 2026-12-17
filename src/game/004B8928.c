#include "common.h"

typedef struct S4B8928_A {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[8];
} S4B8928_A;

typedef struct S4B8928_B {
    u8 unk0;
    u8 pad1[7];
    s32 unk8;
    s32 unkC;
    u8 pad10[4];
} S4B8928_B;

extern S4B8928_A D_0030A160[];
extern S4B8928_B D_003D9370[];
extern s32 D_00221790;
extern s32 func_00505B20(void);
extern s32 func_004A1A60(void *, s32);
extern s32 func_00505328(s32, s32);

void func_004B8928(void) {
    s32 idx = D_0030A160[func_00505B20()].unk4;
    s32 color = (D_003D9370[idx].unk0 != 0) ? 0x80808080 : 0x80404040;

    func_00505328(func_004A1A60(&D_00221790, D_003D9370[idx].unk8), color);
    func_00505328(func_004A1A60(&D_00221790, D_003D9370[idx].unkC), color);
}
