#include "common.h"

/* C adapted from rac3-decomp func_0038B310 (src/boot_elf/text/389978.c, commit d1b82739587f). */
typedef int Quad __attribute__((mode(TI)));
extern u8 *D_00221E20;
extern u8 D_0021FEC0[], D_0021FED0[];
extern s32 D_001D3F40[];

void func_00449E98(s32 y0, s32 y1, s32 x0, s32 x1, unsigned long c) {
    u8 *r;
    u8 *p;
    u8 *q;
    u8 *s;
    u8 *t;
    u8 *q0;
    *(s32 *)(D_00221E20 + 0) = 0x10000005;
    *(s32 *)(D_00221E20 + 4) = 0;
    *(s32 *)(D_00221E20 + 8) = 0;
    *(s32 *)(D_00221E20 + 0xC) = 0x50000005;
    r = D_00221E20;
    D_00221E20 = r + 0x10;
    *(Quad *)(r + 0x10) = *(Quad *)D_0021FEC0;
    *(s16 *)D_00221E20 = -0x7FFF;
    p = D_00221E20;
    q0 = p + 0x10;
    D_00221E20 = q0;
    *(long *)(p + 0x10) = 0x144;
    *(unsigned long *)(q0 + 8) = c;
    s = D_00221E20;
    D_00221E20 = s + 0x10;
    *(Quad *)(s + 0x10) = *(Quad *)D_0021FED0;
    *(s16 *)D_00221E20 = -0x7FFC;
    t = D_00221E20;
    q = t + 0x10;
    D_00221E20 = q;
    *(long *)(t + 0x10) = ((x0 << 4) + D_001D3F40[4] - 8) | ((long)((y0 << 4) + D_001D3F40[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 8) = ((x1 << 4) + D_001D3F40[4] - 8) | ((long)((y0 << 4) + D_001D3F40[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 0x10) = ((x0 << 4) + D_001D3F40[4] - 8) | ((long)((y1 << 4) + D_001D3F40[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 0x18) = ((x1 << 4) + D_001D3F40[4] - 8) | ((long)((y1 << 4) + D_001D3F40[5] - 8) << 16) | 0xFFFFF000000000UL;
    D_00221E20 = D_00221E20 + 0x20;
}
