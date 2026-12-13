/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 12/536 (12 words differ).
 * First differing words at +0x8, +0x18, +0x20, +0x30.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_004F7B70 nonmatching/pal/game/func_004F7B70.c --diff
 */
#include "ee_color.h"
extern void func_004F76C8(u64 **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_004F7B70(u64 **p, s32 tex, s32 unused1, s32 unused2, s32 pitch, s32 w, s32 h, s32 frame, s32 width, s32 height, s32 stride, s32 x, s32 y, s32 x2, s32 y2, s32 u, s32 v, s32 u2, s32 v2) {
    *(*p)++ = 0x1000000000000004UL;
    *(*p)++ = 14;
    *(*p)++ = ((u64)(width - 1) * 65536UL) | ((u64)(height - 1) << 48);
    *(*p)++ = 0x41;
    *(*p)++ = (tex >> 8) | ((u64)pitch << 14) | ((u64)w << 26) | ((u64)h << 30) | 0x400000000UL;
    *(*p)++ = 7;
    *(*p)++ = (frame >> 13) | ((u64)stride * 65536UL);
    *(*p)++ = 0x4d;
    *(*p)++ = 0x30802;
    *(*p)++ = 0x48;
    *(*p)++ = 0x2400000000000001UL;
    *(*p)++ = 1;
    *(*p)++ = ee_rgb(128, 128, 128) | ee_alpha(128);
    *(*p)++ = 0x316;
    func_004F76C8(p, x, y, u, v, x2, y2, u2, v2, 0);
    *(*p)++ = 0x1000000000008001UL;
    *(*p)++ = 14;
    *(*p)++ = 0;
    *(*p)++ = 0x3f;
}
