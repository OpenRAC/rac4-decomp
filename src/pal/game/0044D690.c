#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u64 f10;
    u64 pad18;
    u64 f20;
    u64 pad28;
    u64 f30;
    u64 pad38;
    u64 f40;
    u64 pad48;
    u64 f50;
    u64 pad58;
    u64 f60;
} S_Regs;

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[4];
    u64 f18;
    u64 f20;
    u64 f28;
    u64 f30;
    u64 f38;
    u64 f40;
    u64 f48;
} S_Ctx;

typedef struct {
    u8 pad0[0x250];
    s32 r;
    s32 g;
    s32 b;
} S_Col;

extern s32 D_001DFD78[];
extern u64 D_003D7780[];
extern S_Regs D_003D7700;
extern u32 *D_00221F20;
extern S_Col D_00237340;
extern u64 D_003D7B10[];
extern u32 D_00221370;
extern u32 D_00221374;
extern u32 D_00221378;
extern u32 D_0022137C;

extern void func_0044B3D0(void);

void func_0044D690(S_Ctx *c)
{
    s64 v = (D_001DFD78[0] >> 13) | 0x1000000;

    D_003D7700.f10 = v;
    D_003D7780[0] = v;
    D_00221F20[0] = 0x30000007;
    D_00221F20[1] = (u32)&D_003D7700;
    D_00221F20[2] = 0;
    D_00221F20[3] = 0x50000007;
    D_00221F20 += 4;
    c->fC = 3;
    c->f10 = 0x7C;
    c->f8 = 1;
    c->f4 = 0;
    c->f18 = D_003D7700.f30;
    c->f20 = D_003D7700.f50;
    c->f28 = D_003D7700.f60;
    c->f30 = D_003D7700.f40;
    c->f38 = D_003D7700.f20;
    c->f40 = 0;
    c->f48 = D_003D7700.f10;
    D_003D7B10[0] = (s64)D_00237340.r | ((s64)D_00237340.g << 8) | ((s64)D_00237340.b << 16);
    func_0044B3D0();
    D_00221370 = 0x70000000;
    D_00221374 = 0x70001000;
    D_00221378 = 0x70001400;
    D_0022137C = 0x70001C00;
    c->f0 = 1;
}
