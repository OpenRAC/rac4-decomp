/* cflags: */
/* C from the PAL source src/pal/game/0044D690.c (same code), renamed to the US addresses retail uses. */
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

extern s32 D_001DFCF8[];
extern u64 D_003D7740[];
extern S_Regs D_003D76C0;
extern u32 *D_00221E20;
extern S_Col D_00237240;
extern u64 D_003D7AD0[];
extern u32 D_00221270;
extern u32 D_00221274;
extern u32 D_00221278;
extern u32 D_0022127C;

extern void func_0044AD28(void);

void func_0044CFE8(S_Ctx *c)
{
    s64 v = (D_001DFCF8[0] >> 13) | 0x1000000;

    D_003D76C0.f10 = v;
    D_003D7740[0] = v;
    D_00221E20[0] = 0x30000007;
    D_00221E20[1] = (u32)&D_003D76C0;
    D_00221E20[2] = 0;
    D_00221E20[3] = 0x50000007;
    D_00221E20 += 4;
    c->fC = 3;
    c->f10 = 0x7C;
    c->f8 = 1;
    c->f4 = 0;
    c->f18 = D_003D76C0.f30;
    c->f20 = D_003D76C0.f50;
    c->f28 = D_003D76C0.f60;
    c->f30 = D_003D76C0.f40;
    c->f38 = D_003D76C0.f20;
    c->f40 = 0;
    c->f48 = D_003D76C0.f10;
    D_003D7AD0[0] = (s64)D_00237240.r | ((s64)D_00237240.g << 8) | ((s64)D_00237240.b << 16);
    func_0044AD28();
    D_00221270 = 0x70000000;
    D_00221274 = 0x70001000;
    D_00221278 = 0x70001400;
    D_0022127C = 0x70001C00;
    c->f0 = 1;
}
