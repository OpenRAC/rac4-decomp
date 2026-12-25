/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_001D3F40[];
extern s32 D_00221E20;
extern u128 D_0021FEE0;
extern s32 D_00221270;
extern s32 func_0044DF08(s32, u32, s64);

void func_0044A080(s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 uWidth, s32 vHeight, u64 color, u64 texture) STACK_ARGS;

/* Queues a textured, alpha-blended screen rectangle of width by height pixels at (x, y), which shows the uWidth by vHeight texels at
 * (u, v), with the given color and texture register value. */
void func_0044A080(s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 uWidth, s32 vHeight, u64 color, u64 texture) {
    s32 xo = D_001D3F40[4];
    s32 yo = D_001D3F40[5];
    s32 x0, x1, y0, y1, u0, u1, v0, v1;
    u64 *q;
    u64 z;

    *(u32 *)(D_00221E20 + 0) = 0x10000007;
    *(u32 *)(D_00221E20 + 4) = 0;
    *(u32 *)(D_00221E20 + 8) = 0;
    *(u32 *)(D_00221E20 + 12) = 0x50000007;
    x0 = (x << 4) + xo - 8;
    y0 = (y << 4) + yo - 8;
    x1 = ((x + width) << 4) + xo - 8;
    y1 = ((y + height) << 4) + yo - 8;
    u0 = u << 4;
    u1 = (u + uWidth) << 4;
    v1 = (v + vHeight) << 20;
    v0 = v << 20;
    D_00221E20 += 0x10;
    *(u128 *)D_00221E20 = D_0021FEE0;
    D_00221E20 += 0x10;
    q = (u64 *)D_00221E20;
    z = 0xFFFFF000ULL << 24;
    q[0] = texture;
    q[1] = 0x154;
    q[2] = color;
    q[3] = v0 + u0;
    q[4] = (u64)x0 | ((u64)y0 << 16) | z;
    q[5] = v0 + u1;
    q[6] = (u64)x1 | ((u64)y0 << 16) | z;
    q[7] = v1 + u0;
    q[8] = (u64)x0 | ((u64)y1 << 16) | z;
    q[9] = v1 + u1;
    q[10] = (u64)x1 | ((u64)y1 << 16) | z;
    q[11] = 0;
    D_00221E20 += 0x60;
    func_0044DF08((s32)&D_00221270, 6, texture);
}
