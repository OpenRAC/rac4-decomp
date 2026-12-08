/* SIZE ours 460 / disc 468.
 * The packet constants, cursor temporaries and coordinate stores are scheduled differently; the compiler saves one fewer register.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00449E98 nonmatching/game/func_00449E98.c --diff
 */
#include "common.h"

typedef int Quad __attribute__((mode(TI)));

extern u8 *D_00221E20;
extern Quad D_0021FEC0, D_0021FED0;
extern s32 D_001D3F40[];

void func_00449E98(s32 y0, s32 y1, s32 x0, s32 x1, u64 color)
{
    u8 *cursor;
    u8 *next;

    *(u32 *)(D_00221E20 + 0) = 0x10000005;
    *(u32 *)(D_00221E20 + 4) = 0;
    *(u32 *)(D_00221E20 + 8) = 0;
    *(u32 *)(D_00221E20 + 12) = 0x50000005;

    cursor = D_00221E20;
    D_00221E20 = cursor + 16;
    *(Quad *)(cursor + 16) = D_0021FEC0;
    *(s16 *)D_00221E20 = (s16)0x8001;
    cursor = D_00221E20;
    next = cursor + 16;
    D_00221E20 = next;
    *(u64 *)(cursor + 16) = 0x144;
    *(u64 *)(next + 8) = color;

    cursor = D_00221E20;
    D_00221E20 = cursor + 16;
    *(Quad *)(cursor + 16) = D_0021FED0;
    *(s16 *)D_00221E20 = (s16)0x8004;

    y0 *= 16;
    y1 *= 16;
    x0 *= 16;
    x1 *= 16;
    cursor = D_00221E20;
    next = cursor + 16;
    D_00221E20 = next;
    *(u64 *)(cursor + 16) = (s64)(x0 + D_001D3F40[4] - 8) | ((u64)(s64)(y0 + D_001D3F40[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(u64 *)(next + 8) = (s64)(x1 + D_001D3F40[4] - 8) | ((u64)(s64)(y0 + D_001D3F40[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(u64 *)(next + 16) = (s64)(x0 + D_001D3F40[4] - 8) | ((u64)(s64)(y1 + D_001D3F40[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(u64 *)(next + 24) = (s64)(x1 + D_001D3F40[4] - 8) | ((u64)(s64)(y1 + D_001D3F40[5] - 8) << 16) | 0xFFFFF000000000UL;
    D_00221E20 += 32;
}
