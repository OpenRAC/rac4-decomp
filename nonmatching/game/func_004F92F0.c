/* SIZE ours 892 / disc 912. Packet stores and draw-argument scheduling differ. */
/* cflags: -fno-opt-stack */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_004F92F0 nonmatching/game/func_004F92F0.c --diff */
#include "common.h"
#include "vu0.h"

extern s32 D_001DFCF0[];
extern u8 D_00003E90[];
extern void func_004F6750(u64 **, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Emit texture and palette setup, draw the rectangle, and restore the target. */
void func_004F92F0(u64 **cursor, s32 *count, s32 texture, s32 width, s32 height,
                   s32 x0, s32 y0, s32 x1, s32 y1, s32 flags, s32 palette)
{
    s32 logWidth, logHeight;
    u32 payload;
    s32 right = y1 + 8;
    s32 bottom = x1 + 8;

    *(*cursor)++ = (u64)(*count | 0x640A8000) << 32;
    *(*cursor)++ = 0x118B40000000800AULL;
    *(*cursor)++ = 0;
    if (width & (width - 1))
        logWidth = 31 - plzcw_asm(width);
    else
        logWidth = 30 - plzcw_asm(width);
    if (height & (height - 1))
        logHeight = 31 - plzcw_asm(height);
    else
        logHeight = 30 - plzcw_asm(height);
    *(*cursor)++ = (u64)(texture >> 8) | ((u64)(width >> 6) << 14) |
        ((u64)logWidth << 26) | ((u64)logHeight << 30) |
        0x2000000C01B00000ULL | ((u64)(palette >> 8) << 37);
    *(*cursor)++ = 0;
    *(*cursor)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*cursor)++ = (u64)(texture >> 13) | ((u64)(width >> 6) << 16) | 0xFFFFFF0000000000ULL;
    *(*cursor)++ = 0x50802;
    *(*cursor)++ = (u64)((D_001DFCF0[2] >> 13) | 0x31000000) | (1ULL << 32);
    *(*cursor)++ = 5;
    *(*cursor)++ = 0x80808080;
    payload = ((s32)D_00003E90 >> 3) | 0x14000000;
    *(*cursor)++ = (u32)(*count | 0x720B8000) | 0x1507190E00000000ULL;
    *(*cursor)++ = 0x3F01094F484D41ULL;
    *(*cursor)++ = payload;
    *count += 11;
    func_004F6750(cursor, count, x0, y0, x0 + 8, y0 + 8, x1, y1, bottom, right, flags);
    *(*cursor)++ = (u64)(*count | 0x64028000) << 32;
    *(*cursor)++ = 0x1000000000008001ULL;
    *(*cursor)++ = (D_001DFCF0[2] >> 13) | 0x31000000;
    *(*cursor)++ = (u32)(*count | 0x72028000) | 0x4F0E00000000ULL;
    *(*cursor)++ = payload;
    *(*cursor)++ = 0;
    *count += 2;
}
