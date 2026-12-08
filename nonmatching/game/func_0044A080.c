/* cflags: -fno-opt-stack */
/* BYTES 140/440 (49 words differ).
 * The full-width save frame and call width agree. Packet pointer registers and UV/coordinate computations are still scheduled differently.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_0044A080 nonmatching/game/func_0044A080.c --diff
 */
#include "common.h"

typedef int Quad __attribute__((mode(TI)));

extern u8 *D_00221E20;
extern s32 D_001D3F40[];
extern Quad D_0021FEE0;
extern s32 D_00221270;
extern s32 func_0044DF08(s32, u32, s64);

void func_0044A080(s32 x, s32 y, s32 width, s32 height, s32 u, s32 v,
                   s32 uWidth, s32 vHeight, u64 color, u64 texture)
{
    s32 originX = D_001D3F40[4];
    s32 originY = D_001D3F40[5];
    s64 x0 = x * 16 + originX - 8;
    s64 x1 = (x + width) * 16 + originX - 8;
    u64 y0 = (u64)(s64)(y * 16 + originY - 8) << 16;
    u64 y1 = (u64)(s64)((y + height) * 16 + originY - 8) << 16;
    u8 *cursor;
    u8 *next;

    *(u32 *)(D_00221E20 + 0) = 0x10000007;
    *(u32 *)(D_00221E20 + 4) = 0;
    *(u32 *)(D_00221E20 + 8) = 0;
    *(u32 *)(D_00221E20 + 12) = 0x50000007;
    cursor = D_00221E20;
    D_00221E20 = cursor + 16;
    *(Quad *)(cursor + 16) = D_0021FEE0;

    cursor = D_00221E20;
    next = cursor + 16;
    D_00221E20 = next;
    *(u64 *)(cursor + 16) = texture;
    *(u64 *)(next + 8) = 0x154;
    *(u64 *)(next + 16) = color;
    *(u64 *)(next + 24) = (s32)(((u32)v << 20) + ((u32)u << 4));
    *(u64 *)(next + 32) = x0 | y0 | 0xFFFFF000000000UL;
    *(u64 *)(next + 40) = (s32)(((u32)v << 20) + (((u32)u + uWidth) << 4));
    *(u64 *)(next + 48) = x1 | y0 | 0xFFFFF000000000UL;
    *(u64 *)(next + 56) = (s32)((((u32)v + vHeight) << 20) + ((u32)u << 4));
    *(u64 *)(next + 64) = x0 | y1 | 0xFFFFF000000000UL;
    *(u64 *)(next + 72) = (s32)((((u32)v + vHeight) << 20) + (((u32)u + uWidth) << 4));
    *(u64 *)(next + 80) = x1 | y1 | 0xFFFFF000000000UL;
    *(u64 *)(next + 88) = 0;
    D_00221E20 += 96;
    func_0044DF08((s32)&D_00221270, 6, texture);
}
