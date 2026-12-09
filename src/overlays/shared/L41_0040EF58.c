#include "common.h"

extern s32 func_004DAC28(s32, s32, f32);
extern s32 func_00540020(s32);
extern void func_005C19A0(s32, s32);
extern void func_005C1A90(s32, u32);
extern void func_L00_0069BED8(s32, f32, f32);
extern s32 func_L00_0069C7A8(s32 handle, u32 value);
extern s32 func_L00_0069D028(s32, s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern f32 D_002203DC;
extern f32 D_002203FC;
extern f32 D_00381598[];
extern f32 D_003815B0[];
extern u8 D_375B50[];
f32 D_002212D8[2] = { 0.0f, 0.0f };

// Arm object arg0's slot, set the entry at arg1 and fire the timed calls with the computed weight.
void func_L41_0040EF58(s32 arg0, s32 arg1) {
    f32 f20;
    f32 f0;
    f32 f1;
    f32 f2;
    s32 off;
    s32 s3;
    s32 s4;
    s32 v;
    u8 *p;

    f20 = 0.15f;
    s4 = func_L00_0069DC90();
    func_L00_0069DC48(arg0);
    s3 = func_00540020(arg0);
    off = arg1 * 0x18 + arg0 * 0x60;
    D_002212D8[arg0] = 4.0f;
    p = (u8 *)D_375B50 + off;
    p[0x14] = 1;
    func_L00_0069D028(0xA0001, 1);
    func_005C19A0(0xA0001, *(s32 *)(D_375B50 + 8 + off));
    v = *(s32 *)(D_375B50 + 8 + off);
    f1 = D_003815B0[s3];
    if (v != 0 && f1 != 0.0f) {
        f2 = (f32)func_004DAC28(v, -1, f1 * D_002203DC) / D_002203FC;
    } else {
        f2 = 0.0f;
    }
    f0 = f2 * 0.5f + 0.03f;
    if (f20 < f0) {
        f20 = f0;
    }
    func_L00_0069BED8(0xA0001, f20, D_00381598[s3] + 0.055f);
    func_005C1A90(0xA0001, 0x80D0D0D0);
    func_L00_0069C7A8(0xA0001, 0x40000000);
    func_L00_0069DC48(s4);
}
