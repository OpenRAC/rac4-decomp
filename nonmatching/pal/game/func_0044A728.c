/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 34/440 (16 words differ).
 * First differing words at +0x10, +0x18, +0x20, +0x28.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_0044A728 nonmatching/pal/game/func_0044A728.c --diff
 */
#include "vu0.h"
extern s32 D_001D3FC0[];
extern u8 *D_00221F20;
extern vu0_q D_0021FF80;
extern u8 D_00221370[];
extern int func_0044E5B0(void *, int, u64);
void func_0044A728(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 du, s32 dv, u64 color, u64 tex) {
    enum { DMA_CNT = 1, VIF_DIRECT = 0x50, QWC = 7 };
    s32 ox = D_001D3FC0[4], oy = D_001D3FC0[5];
    s32 x0 = (x << 4) + ox - 8, x1 = ((x + w) << 4) + ox - 8;
    s64 y0 = (s64)((y << 4) + oy - 8) << 16;
    s64 y1 = (s64)(((y + h) << 4) + oy - 8) << 16;
    s32 u0 = u << 4, u1 = (u + du) << 4, v0 = v << 20, v1 = (v + dv) << 20;
    u64 *p;
    ((u32 *)D_00221F20)[0] = (DMA_CNT << 28) | QWC;
    ((u32 *)D_00221F20)[1] = 0;
    ((u32 *)D_00221F20)[2] = 0;
    ((u32 *)D_00221F20)[3] = (VIF_DIRECT << 24) | QWC;
    D_00221F20 += 16;
    *(vu0_q *)D_00221F20 = D_0021FF80;
    D_00221F20 += 16;
    p = (u64 *)D_00221F20;
    p[0] = tex;
    p[1] = 0x154;
    p[2] = color;
    p[3] = v0 + u0;
    p[4] = x0 | y0 | 0xfffff000000000UL;
    p[5] = v0 + u1;
    p[6] = x1 | y0 | 0xfffff000000000UL;
    p[7] = v1 + u0;
    p[8] = x0 | y1 | 0xfffff000000000UL;
    p[9] = v1 + u1;
    p[10] = x1 | y1 | 0xfffff000000000UL;
    p[11] = 0;
    D_00221F20 += 96;
    func_0044E5B0(D_00221370, 6, tex);
}
