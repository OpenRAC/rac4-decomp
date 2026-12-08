/* Not matched: PAL SCES_532.85.
 * BYTES 28/632 (8 words differ).
 * Only the sine branch is scheduled differently: ours issues abs.s (and move a0) right after the call,
 * retail converts amp first, then abs.s, the conversion of base, move a0 and the multiply.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00598978 nonmatching/pal/shared/func_L00_00598978.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[8];
    s32 f8;
    u32 fC;
    s32 f10;
} Type1;

typedef struct {
    f32 x;
    f32 y;
} Type2;

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    f32 f14;
    s32 f18;
} Type3;

s32 D_0021E2B8 = 0;
s32 D_0021E2BC = 0;
s32 D_0021E2C0__pal = 0;
s32 D_0021E2C4 = 0;
s32 D_0021E2C8 = 0;
s32 D_0021E2CC = 0;
s32 D_0021E2D0 = 0;
extern Type1 *D_002221B0;
extern u128 *D_00222350__pal;
extern s32 *D_00222354__pal;
extern f32 *D_00222358__pal;
extern Type3 D_0022C790[];
extern s32 D_0023BF74[];
extern u128 D_0022C750[];
extern u8 D_004B1210[];
extern void func_0044D538(void *context, s32 texture);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DAB0(void *p, s32 flags);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32 low, f32 high);
extern f32 func_004543B8(f32);
extern f32 func_00454158(f32);

/* Draws a grey quad whose alpha pulses with |sin| (or flickers), with random UVs from D_004B1210. */
void func_L00_00598978(void)
{
    u32 rgba;
    s32 base;
    s32 amp;
    s32 grey;
    s32 color;
    f32 level;
    f32 scale;
    f32 u0;
    f32 v0;
    Type2 *src;
    s32 i;
    s32 j;

    func_0044D538(&D_00222350__pal, D_002221B0->f8);
    func_0044D960(&D_00222350__pal, D_002221B0->f10, 1, 1);
    rgba = D_002221B0->fC;
    if (rgba != 0) {
        amp = rgba >> 24;
        base = (rgba >> 16) & 0xFF;
        grey = rgba & 0xFF;
    } else {
        amp = D_0021E2B8;
        base = D_0021E2BC;
        grey = D_0021E2C0__pal;
    }
    if (D_0022C790[0].f11 != 0) {
        color = ((D_0021E2C8 + func_00472560(D_0021E2CC)) << 24) | (D_0021E2D0 << 16) | (D_0021E2D0 << 8) | D_0021E2D0;
    } else {
        level = func_00454158(func_004543B8(D_0023BF74[0] * 0.0174532924f));
        level = amp * __builtin_fabsf(level) + base;
        color = (((s32)level + func_00472560(base)) << 24) | (grey << 16) | (grey << 8) | grey;
    }
    D_00222354__pal[0] = color;
    D_00222354__pal[1] = color;
    D_00222354__pal[2] = color;
    D_00222354__pal[3] = color;
    scale = D_0021E2C4;
    u0 = func_004725D8(0.0f, 1.0f);
    v0 = func_004725D8(0.0f, 1.0f);
    src = (Type2 *)(D_004B1210 + func_00472560(8) * 0x20);
    for (i = 0; i < 4; i++) {
        D_00222358__pal[i * 2] = src->x * scale + u0;
        D_00222358__pal[i * 2 + 1] = src->y * scale + v0;
        src++;
    }
    for (j = 0; j < 4; j++) {
        D_00222350__pal[j] = D_0022C750[j];
    }
    func_0044DAB0(&D_00222350__pal, 1);
}
