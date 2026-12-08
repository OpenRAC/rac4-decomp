/* Not matching yet: SIZE ours 520 / disc 776. Texture branches share packet field calculations, shrinking the generated function.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00462608 nonmatching/game/func_00462608.c --diff
 */
#include "vu0.h"

typedef struct { u64 word; u64 unused; } PacketWord;
typedef struct { s32 f0; s16 width, height, mode, fA, fC, fE; } Texture;
extern s32 D_001DFCF0[];
extern PacketWord D_00241CE0[], D_00241CF8[];

/* Build four texture-packet words from a texture or a fallback descriptor. */
void func_00462608(PacketWord *out, const Texture *tex, s32 a, s32 b, s32 c, s32 d, s32 index)
{
    s32 offset = D_001DFCF0[0x2C / 4] >> 8;
    s32 width = tex->width >> 9;
    s32 doubleWidth = tex->width >> 8;
    s32 heightLog = 30 - plzcw_asm(tex->height);
    s32 widthLog = 30 - plzcw_asm(tex->width);
    u64 type = 0x20 | ((u64)a << 32) | ((u64)b << 6);
    u64 third, fourth;

    width = width > 0 ? width : 1;
    doubleWidth = doubleWidth > 0 ? doubleWidth : 1;
    if (index >= 0) {
        out[0].word = type | (tex->mode ? (u64)(tex->mode - 1) << 2 : 0);
        out[1].word = (u64)c | ((u64)d << 2) | ((u64)index << 24);
        third = ((u64)widthLog << 26) | ((u64)heightLog << 30) |
                ((u64)doubleWidth << 14) | ((u64)(tex->fA + offset) << 37) |
                ((u64)1 << 34) | ((u64)1 << 63);
        if (!tex->mode) {
            third |= ((D_001DFCF0[0x44 / 4] + tex->f0 * 4) >> 8) | 0x1B00000;
            fourth = ((u64)0x8000 << 39) | ((u64)0x8000 << 19) | 0x4000;
        } else {
            third |= 0x1300000;
            fourth = ((u64)width << 14) | ((u64)(tex->fC + offset) << 20) |
                     ((u64)(tex->fE + offset) << 40) | ((u64)1 << 34) | ((u64)1 << 54);
        }
        out[2].word = third;
        out[3].word = fourth;
    } else {
        out[0].word = type;
        out[1].word = 5;
        if (index < -1) {
            const PacketWord *fallback = index == -3 ? D_00241CF8 : D_00241CE0;
            out[2].word = fallback[0].word;
            out[3].word = fallback[1].word;
        } else {
            out[2].word = (D_001DFCF0[0x10 / 4] >> 8) | 0xC004000 |
                          ((((u64)0x8000 << 29) | 0x9800) << 19);
            out[3].word = 0;
        }
    }
}
