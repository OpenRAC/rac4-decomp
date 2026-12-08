/* SIZE ours 888 / disc 956. Packet stores and coordinate setup still differ with the correct stack-save mode. */
/* cflags: -fno-opt-stack */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_004F8F30 nonmatching/game/func_004F8F30.c --diff */
#include "common.h"
#include "vu0.h"

extern s32 D_001DFCF0[];
extern void func_004F6648(u64 **, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Emit the packet for a textured rectangle and restore the target state. */
void func_004F8F30(u64 **cursor, s32 texture, s32 width, s32 height, s32 x0,
                   s32 y0, s32 x1, s32 y1, s32 flags, s32 palette)
{
    s32 logWidth, logHeight;

    *(*cursor)++ = 0x1000000000000009ULL;
    *(*cursor)++ = 0xE;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3F;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x19;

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
    *(*cursor)++ = 7;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x15;
    *(*cursor)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*cursor)++ = 0x41;
    *(*cursor)++ = (u64)(texture >> 13) | ((u64)(width >> 6) << 16) | 0xFFFFFF0000000000ULL;
    *(*cursor)++ = 0x4D;
    *(*cursor)++ = 0x50802;
    *(*cursor)++ = 0x48;
    *(*cursor)++ = (u64)((D_001DFCF0[2] >> 13) | 0x31000000) | (1ULL << 32);
    *(*cursor)++ = 0x4F;
    *(*cursor)++ = 5;
    *(*cursor)++ = 9;
    *(*cursor)++ = 0x2400000000000001ULL;
    *(*cursor)++ = 1;
    *(*cursor)++ = 0x80808080;
    *(*cursor)++ = 0x316;
    func_004F6648(cursor, x0, y0, x0 + 8, y0 + 8, x1, y1, x1 + 8, y1 + 8, flags);
    *(*cursor)++ = 0x1000000000000003ULL;
    *(*cursor)++ = 0xE;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3F;
    *(*cursor)++ = (D_001DFCF0[2] >> 13) | 0x31000000;
    *(*cursor)++ = 0x4F;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3F;
}
