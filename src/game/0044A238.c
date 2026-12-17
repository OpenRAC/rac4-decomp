/* cflags: */
/* C from the PAL source src/pal/game/0044A8E0.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_001D3F40[];
extern s32 D_00221E20;
extern u128 D_0021FEE0;
extern s32 D_00221270;
extern s32 func_0044DF08(s32, u32, s64);

void func_0044A238(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u64 arg4, u64 arg5, f32 f12, f32 f13, f32 f14, f32 f15) {
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 u1;
    s32 v1;
    u64 *q;
    u64 z;
    f32 scale = 16.0f;
    s32 yo;
    s32 xo;

    xo = D_001D3F40[4];
    yo = D_001D3F40[5];
    *(u32 *)(D_00221E20 + 0) = 0x10000007;
    u1 = (arg0 + arg2) << 4;
    *(u32 *)(D_00221E20 + 4) = 0;
    *(u32 *)(D_00221E20 + 8) = 0;
    *(u32 *)(D_00221E20 + 12) = 0x50000007;
    y0 = (s32)(f13 * scale) + yo - 8;
    y1 = (s32)((f13 + f15) * scale) + yo - 8;
    x0 = (s32)(f12 * scale) + xo - 8;
    x1 = (s32)((f12 + f14) * scale) + xo - 8;
    D_00221E20 += 0x10;
    *(u128 *)D_00221E20 = D_0021FEE0;
    D_00221E20 += 0x10;
    q = (u64 *)D_00221E20;
    v1 = (arg1 + arg3) << 20;
    z = 0xFFFFF000ULL << 24;
    q[0] = arg5;
    q[1] = 0x154;
    q[2] = arg4;
    q[3] = (arg1 << 20) + (arg0 << 4);
    q[4] = (u64)x0 | ((u64)y0 << 16) | z;
    q[5] = (arg1 << 20) + u1;
    q[6] = (u64)x1 | ((u64)y0 << 16) | z;
    q[7] = v1 + (arg0 << 4);
    q[8] = (u64)x0 | ((u64)y1 << 16) | z;
    q[9] = v1 + u1;
    q[10] = (u64)x1 | ((u64)y1 << 16) | z;
    q[11] = 0;
    D_00221E20 += 0x60;
    func_0044DF08((s32)&D_00221270, 6, arg5);
}
