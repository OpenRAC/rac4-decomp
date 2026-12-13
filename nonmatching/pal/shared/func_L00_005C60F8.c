/* PAL SCES_532.85 near miss. BYTES 15/700 (10 words differ).
 * First differing words at +0x1D4, +0x1E8, +0x1EC, +0x1F4.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_005C60F8 nonmatching/pal/shared/func_L00_005C60F8.c --diff
 */
#include "common.h"
enum { PacketCount = 14, Direct = 5, Continue = 1 };
typedef struct {
    u8 pad[0x160];
    s16 w, h, mode, page, x, y;
    u16 fmt;
    s16 z;
} Display;
extern Display D_L00_00206AC0;
extern u64 D_L00_0021DAD8;
extern u64 *D_L00_00222FE0;
extern void func_00453E48(void *, s32);
extern void func_00138AA0(void *, s32, s32, s32, s32, s32);
void func_L00_005C60F8(s32 w, s32 h, s32 addr, s32 flag, u32 color) {
    Display *d = &D_L00_00206AC0;
    u64 *p, *q;
    s32 n;
    d->page = addr >> 13;
    d->w = 1 << w;
    d->h = 1 << h;
    D_L00_0021DAD8 = (addr >> 8) | ((u64)(1 << (w - 6 > 0 ? w - 6 : 1)) << 14) | ((u64)w << 26) |
                     ((u64)h << 30) | 0x400000000UL;
    func_00453E48(D_L00_00222FE0, 240);
    ((u32 *)D_L00_00222FE0)[0] = (Continue << 28) | PacketCount;
    ((u32 *)D_L00_00222FE0)[1] = 0;
    ((u32 *)D_L00_00222FE0)[2] = 0;
    ((u32 *)D_L00_00222FE0)[3] = (Direct << 28) | PacketCount;
    D_L00_00222FE0 += 2;
    p = D_L00_00222FE0;
    p[0] = 0x1000000000000008UL;
    p[1] = 14;
    p = D_L00_00222FE0 + 2;
    D_L00_00222FE0 = p;
    func_00138AA0(p, d->mode, d->w, d->h, 3, 0);
    ((struct { u64 page : 9; } *)p)->page = d->page;
    if (!flag)
        p[2] = d->z | ((u64)(d->fmt & 15) << 24);
    else {
        n = w + h;
        if (n > 16)
            n = 16;
        p[2] = ((addr - (4 << n)) >> 13) | ((u64)(d->fmt & 15) << 24);
    }
    q = D_L00_00222FE0 + 16;
    D_L00_00222FE0 = q;
    q[0] = 0x1000000000000001UL;
    q[1] = 14;
    q[2] = 0x30003;
    q[4] = 0x4400000000008001UL;
    q[3] = 0x47;
    q[5] = 0x4410;
    q[6] = 0x106;
    q[7] = color;
    q[8] = (0x8000 - D_L00_00206AC0.w * 8) | ((u64)(0x8000 - D_L00_00206AC0.h * 8) << 16);
    q[9] = (0x8000 + D_L00_00206AC0.w * 8) | ((u64)(0x7FF0 + D_L00_00206AC0.h * 8) << 16);
    D_L00_00222FE0 += 10;
}
