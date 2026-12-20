#include "common.h"
/* Kotor: from the permuter draft E:\Scratch\permuter_inbox\func_004AF280_6B.c; the float parameters of func_00497AE0 come before its third int parameter, which sets retail's argument load order. */

typedef struct S4AF280_A {
    u8 pad0[0x58];
    s32 unk58;
    f32 unk5C;
    u8 pad60[4];
} S4AF280_A;

extern S4AF280_A D_003092A0[];
extern u8 *D_003367B8[];
extern s32 D_002216B0;
extern s32 func_00505B20(void);
extern u8 *func_00510BE8(s32);
extern s32 func_004A1A60(void *, s32);
extern s32 func_00497AE0(s32, s32, f32, f32, s32);

void func_004AF280(void) {
    s32 idx = func_00505B20();
    S4AF280_A *s1 = &D_003092A0[idx];
    u8 *v0 = func_00510BE8(idx);
    f32 f1 = *(f32 *)(D_003367B8[v0[0x2FEA]] + 0x2FBC);

    if (f1 != s1->unk5C) {
        s32 s0;
        s1->unk5C = f1;
        s0 = func_004A1A60(&D_002216B0, 5);
        func_00497AE0(s0, func_004A1A60(&D_002216B0, 6), s1->unk5C, 0.0f, s1->unk58);
    }
}
