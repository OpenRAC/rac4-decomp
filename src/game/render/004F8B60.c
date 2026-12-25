/* cflags: -fno-rerun-loop-opt */
#include "common.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[8];
    s32 f28;
    u8 pad2C[8];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
} Config;

extern s32 D_001DFCF0[];
extern Config D_00328A40;
extern u32 *display_list_cursor;

/* Appends a screen-wide effect pass to the packet list: sets its registers, then draws one sprite for every 16 pixels of
 * the screen's width. Each sprite reads the left 8 pixels of its 16 and writes them 8 pixels to the right. */
void func_004F8B60(void)
{
    u64 *start = (u64 *)(display_list_cursor + 4);
    u64 *p = start;
    s32 x;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 count;
    long step;
    s32 i;
    u32 qwc;

    *p++ = 0x1000000000000008UL;
    *p++ = 0xE;
    *p++ = (D_001DFCF0[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
    *p++ = 0x4D;
    *p++ = (D_001DFCF0[2] >> 13) | 0x31000000 | 0x100000000UL;
    *p++ = 0x4F;
    *p++ = 0x30000;
    *p++ = 0x48;
    *p++ = 0;
    *p++ = 0x19;
    *p++ = ((u64)(D_00328A40.f18 - 1) << 16) | ((u64)(D_00328A40.f1C * 2 - 1) << 48);
    *p++ = 0x41;
    *p++ = 0;
    *p++ = 0x3F;
    *p++ = 0;
    *p++ = 0x15;
    *p++ = ((s64)D_001DFCF0[2] >> 8) | ((s64)D_00328A40.f28 << 14) | 0xEAB200000UL;
    *p++ = 7;
    *p++ = 0x2400000000000001UL;
    *p++ = 1;
    *p++ = 0x3F80000080808080UL;
    *p++ = 0x316;
    x = D_00328A40.f34 & -0x40;
    x1 = (D_00328A40.f3C + 0x3F) & -0x40;
    count = (x1 - x) >> 4;
    y0 = (D_00328A40.f38 * 2) & -0x40;
    y1 = (D_00328A40.f40 * 2 + 0x3F) & -0x40;
    *p++ = count | 0x8000 | 0x4400000000000000UL;
    *p++ = 0x5353;
    step = 0x10;
    for (i = 0; i < count; i++) {
        *p++ = ((x << 4) + 8) | ((s64)((y0 << 4) + 8) << 16);
        *p++ = ((x << 4) + 0x80) | ((s64)(y0 << 4) << 16);
        *p++ = (((x + 8) << 4) + 8) | ((s64)((y1 << 4) + 8) << 16);
        *p++ = ((x + 16) << 4) | ((s64)(y1 << 4) << 16);
        x += step;
    }
    qwc = (u32)((u8 *)p - (u8 *)start) >> 4;
    display_list_cursor[0] = qwc | 0x10000000;
    display_list_cursor[1] = 0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = qwc | 0x50000000;
    display_list_cursor = (u32 *)((u8 *)display_list_cursor + ((qwc << 4) + 0x10));
}
