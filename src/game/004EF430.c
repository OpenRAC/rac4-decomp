#include "common.h"

extern s32 D_221EAC;
extern s32 D_221EB0;
extern s32 D_221EA8;
extern s32 D_221EB4;
extern s32 D_221EB8;
extern s32 D_221EBC;
extern s32 D_221EC0;
s32 D_221EC4 = 0;
extern s32 D_221EC8;
extern s32 D_221ECC;
extern s32 D_221ED0;
extern s32 D_221ED4;
extern s32 D_221ED8;
s32 D_221EE8 = 0;
extern u8 D_22597F[1];
extern void func_004F0978();
extern void func_00142090();
extern s32 func_004F1AE8(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_004EF6D0();
extern void func_004F1BF0();
extern void func_004F0660();
extern void func_004F0778();
extern void func_004F2268();
extern void func_004F1E38();
extern s32 func_0045CE88();
extern s32 func_001269A0();
extern void func_00127AD0();
extern void func_004F0A70();
extern void func_00139940();
extern void func_004F03D0();
extern s32 func_001268B0();
extern void func_004F05C0();
extern void func_00127738();

typedef struct { s32 f0; void *f4; s32 f8; s32 fC; void *f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 pad[3]; } S_004EF430;

void func_004EF430(s32 a, s32 b, s32 c) {
    S_004EF430 s;
    s32 t;
    *(volatile u32 *)0x1000E000 |= 3;
    *(volatile u32 *)0x1000E010 = 4;
    func_004F0978(D_221EBC);
    func_00142090();
    func_004F1AE8(D_221ED4, D_221EB8, 0xEC800, D_221EC4, D_221EB4, 0x100, D_221ECC, 0x200);
    func_004EF6D0(D_221ED8, D_221EC0, 0xC000, 3);
    func_004F1BF0(D_221ED4, 0, 0, func_004F0660, D_221EBC);
    func_004F1BF0(D_221ED4, 3, c, func_004F0778, D_221EBC);
    func_004F2268(D_221EA8, (D_221EAC & 0xFFFFFFF) | 0x20000000, D_221EB0, 2);
    s.f4 = func_004F1E38;
    s.f8 = D_221EC8;
    s.fC = 0x4000;
    s.f14 = func_0045CE88();
    s.f10 = D_22597F;
    s.f20 = 0;
    t = func_001269A0(&s);
    D_221EE8 = t;
    func_00127AD0(t, D_221ED4);
    func_004F0A70(D_221ED0, a, b);
    func_00139940(func_004F03D0);
    t = func_001268B0(2, func_004F05C0, 0);
    *(s32 *)(D_221ED4 + 0xB0) = t;
    func_00127738(2);
}
