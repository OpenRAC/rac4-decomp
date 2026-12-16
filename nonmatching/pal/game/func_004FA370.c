/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 57/912 (25 words differ).
 * First differing words at +0x8, +0x10, +0x18, +0x20.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_004FA370 nonmatching/pal/game/func_004FA370.c --diff
 */
#include "ee_color.h"
#include "vu0.h"
typedef struct {
    u64 *pairs;
} PalCommandCursor;
extern struct {
    s32 pad[2], addr;
} D_001DFD70;
extern u8 D_00003E90;
extern void func_004F77D0(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_004FA370(PalCommandCursor *p, s32 *n, s32 addr, s32 w, s32 h, s32 x, s32 y, s32 u, s32 v, s32 color, s32 palette) {
    u64 **q = &p->pairs;
    s32 a, b;
    u64 dims, clut;
    enum { format = 0x1B };
    *(*q)++ = (u64)(*n | 0x640A8000) << 32;
    *(*q)++ = 0x118B40000000800AULL;
    *(*q)++ = 0;
    a = w & (w - 1) ? 31 - plzcw_asm(w) : 30 - plzcw_asm(w);
    b = h & (h - 1) ? 31 - plzcw_asm(h) : 30 - plzcw_asm(h);
    dims = ((u64)a << 26) | (format << 20);
    clut = ((u64)(palette >> 8) << 37) | 0xC00000000ULL;
    *(*q)++ = (addr >> 8) | ((u64)(w >> 6) << 14) | dims | ((u64)b << 30) | clut | 0x2000000000000000ULL;
    *(*q)++ = 0;
    *(*q)++ = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
    *(*q)++ = (addr >> 13) | ((u64)(w >> 6) << 16) | 0xFFFFFF00000000ULL;
    *(*q)++ = 0x50802;
    *(*q)++ = ((D_001DFD70.addr >> 13) | 0x31000000) | 0x100000000ULL;
    *(*q)++ = 5;
    *(*q)++ = ee_rgb(128, 128, 128) | ee_alpha(128);
    *(*q)++ = (u32)(*n | 0x720B8000) | 0x1507190E00000000ULL;
    *(*q)++ = 0x3F01094F484D41ULL;
    *(*q)++ = (u32)(((s32)&D_00003E90 >> 3) | 0x14000000);
    *n += 11;
    func_004F77D0(p, n, x, y, x + 8, y + 8, u, v, u + 8, v + 8, color);
    *(*q)++ = (u64)(*n | 0x64028000) << 32;
    *(*q)++ = 0x1000000000008001ULL;
    *(*q)++ = (D_001DFD70.addr >> 13) | 0x31000000;
    *(*q)++ = (u32)(*n | 0x72028000) | 0x4F0E00000000ULL;
    *(*q)++ = (u32)(((s32)&D_00003E90 >> 3) | 0x14000000);
    *(*q)++ = 0;
    *n += 2;
}
