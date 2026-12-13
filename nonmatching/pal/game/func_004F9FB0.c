/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 20/956 (20 words differ).
 * First differing words at +0x10, +0x18, +0x20, +0x28.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_004F9FB0 nonmatching/pal/game/func_004F9FB0.c --diff
 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
extern struct {
    int pad[2], depth;
} D_001DFD70;
extern void func_004F76C8(u64 **, int, int, int, int, int, int, int, int, int);
void func_004F9FB0(u64 **p, int base, int w, int h, int x, int y, int r, int b, int z, int cb) {
    enum { PSMT8H = 27 };
    int tw, th;
    int u = x + 8, v = y + 8, u2 = r + 8, v2 = b + 8;
    *(*p)++ = 0x1000000000000009UL;
    *(*p)++ = 14;
    *(*p)++ = 0;
    *(*p)++ = 0x3F;
    *(*p)++ = 0;
    *(*p)++ = 0x19;
    tw = w & (w - 1) ? 31 - plzcw_asm(w) : 30 - plzcw_asm(w);
    th = h & (h - 1) ? 31 - plzcw_asm(h) : 30 - plzcw_asm(h);
    *(*p)++ = (base >> 8) | ((u64)(w >> 6) << 14) | ((u64)PSMT8H << 20) | ((u64)tw << 26) | ((u64)th << 30) |
              (3UL << 34) | ((u64)(cb >> 8) << 37) | (1UL << 61);
    *(*p)++ = 7;
    *(*p)++ = 0;
    *(*p)++ = 0x15;
    *(*p)++ = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
    *(*p)++ = 0x41;
    *(*p)++ = (base >> 13) | ((u64)(w >> 6) << 16) | 0xFFFFFF00000000UL;
    *(*p)++ = 0x4D;
    *(*p)++ = 0x50802;
    *(*p)++ = 0x48;
    *(*p)++ = (D_001DFD70.depth >> 13) | 0x31000000UL | (1UL << 32);
    *(*p)++ = 0x4F;
    *(*p)++ = 5;
    *(*p)++ = 9;
    *(*p)++ = 0x2400000000000001UL;
    *(*p)++ = 1;
    *(*p)++ = (u64)ee_rgb(128, 128, 128) | (u64)ee_alpha(128);
    *(*p)++ = 0x316;
    func_004F76C8(p, x, y, u, v, r, b, u2, v2, z);
    *(*p)++ = 0x1000000000000003UL;
    *(*p)++ = 14;
    *(*p)++ = 0;
    *(*p)++ = 0x3F;
    *(*p)++ = (D_001DFD70.depth >> 13) | 0x31000000UL;
    *(*p)++ = 0x4F;
    *(*p)++ = 0;
    *(*p)++ = 0x3F;
}
