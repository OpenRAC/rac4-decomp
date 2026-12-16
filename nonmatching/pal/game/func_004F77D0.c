/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 35/496 (21 words differ).
 * First differing words at +0x0, +0x8, +0x10, +0x2C.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_004F77D0 nonmatching/pal/game/func_004F77D0.c --diff
 */
#include "ee_masks.h"

typedef union {
    u32 *w;
    u64 *q;
} PalCommandCursor;
extern u8 D_00003EB0[], D_00003E90[];

void func_004F77D0(PalCommandCursor *p, s32 *n, s32 x, s32 y, s32 u, s32 v, s32 x1, s32 y1, s32 u1, s32 v1, s32 z) {
    s32 dx = x1 - x;
    s32 count = dx >> 9;
    s32 du = (u1 - u) / count;
    s32 step = dx / count;
    *p->w++ = *n | 0x6C038000;
    *p->w++ = 0x8002;
    *p->w++ = v1 | 0x20000000;
    *p->w++ = 0x53;
    *p->w++ = count;
    *p->w++ = u;
    *p->w++ = v;
    *p->w++ = y1;
    *p->w++ = du;
    *p->w++ = x;
    *p->w++ = y;
    *p->w++ = z;
    *p->w++ = step;
    *p->w++ = ((s32)D_00003EB0 >> 3) | 0x14000000;
    *n += 10;
    *p->w++ = *n | 0x64018000;
    *p->w++ = 0x8001;
    *p->w++ = ee_set_flag(0, 28);
    *p->w++ = *n | 0x72028000;
    *p->w++ = 0x3F0E;
    *p->w++ = ((s32)D_00003E90 >> 3) | 0x14000000;
    *n += 2;
}
