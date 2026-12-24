/* Not matching yet: BYTES 155/852 (tools/try_func.py func_004F9770 --diff). Not part of the build. */
/* BYTES 155/852 (55 words differ). The command payload is reconstructed; packet stores and coordinate arguments still schedule differently. */
/* cflags: -fno-opt-stack */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_004F9770 nonmatching/game/func_004F9770.c --diff */
#include "common.h"
#include "vu0.h"

extern s32 D_001DFCF0[];
extern u8 D_00003E90[];
extern void func_004F6750(u64 **, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Emit an unpaletted textured rectangle and restore the target state. */
void func_004F9770(u64 **cursor, s32 *count, s32 texture, s32 width, s32 height,
                   s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 logWidth, logHeight;
    u32 payload;

    *(*cursor)++ = (u64)(*count | 0x640B8000) << 32;
    *(*cursor)++ = 0x11AB40000000800BULL;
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
        ((u64)logWidth << 26) | ((u64)logHeight << 30) | (1ULL << 34);
    *(*cursor)++ = 0;
    *(*cursor)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*cursor)++ = (u64)(texture >> 13) | ((u64)(width >> 6) << 16);
    *(*cursor)++ = 0x30802;
    *(*cursor)++ = (u64)((D_001DFCF0[2] >> 13) | 0x31000000) | (1ULL << 32);
    *(*cursor)++ = 0x8000000088ULL;
    *(*cursor)++ = 5;
    *(*cursor)++ = 0x80808080;
    payload = ((s32)D_00003E90 >> 3) | 0x14000000;
    *(*cursor)++ = (u32)(*count | 0x720C8000) | 0x1507190E00000000ULL;
    *(*cursor)++ = 0x3F0109434F484D41ULL;
    *(*cursor)++ = payload;
    *count += 12;
    func_004F6750(cursor, count, x0, y0, x0 + 8, y0 + 8, x1, y1, x1 + 8, y1 + 8, 0);
    *(*cursor)++ = (u64)(*count | 0x64028000) << 32;
    *(*cursor)++ = 0x1000000000008001ULL;
    *(*cursor)++ = (D_001DFCF0[2] >> 13) | 0x31000000;
    *(*cursor)++ = (u32)(*count | 0x72028000) | 0x4F0E00000000ULL;
    *(*cursor)++ = payload;
    *count += 2;
}
