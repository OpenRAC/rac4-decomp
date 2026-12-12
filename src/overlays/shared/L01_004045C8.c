/* cflags: @divpad */
/* Ported from func_L01_0034C378 in OpenRAC rac3-decomp (src/levels/shared/L01_00348620.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"

typedef struct {
    u8 pad0[0x228];
    s32 w228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 w250;
    s32 w254;
    s32 w258;
} G_0034C300;
extern G_0034C300 D_0023FE40;
extern void func_00546B38(void);

extern u8 D_00222ACC;
extern u8 D_00222ACD;
extern u8 D_00222ACE;
extern f32 D_00222AD0;
extern f32 D_00222AD4;
extern f32 D_00222AD8;
extern f32 D_00222ADC;
void func_L01_004045C8(u8 *obj)
{
    extern void func_0055D148(s32 *);
    extern void func_00546B38(void);
    f32 t, r, g, b, a, x, y, z;
    if (*(s32 *)(obj + 0x4C) > 0) {
        func_0055D148((s32 *)(obj + 0x4C));
        t = (f32)*(s32 *)(obj + 0x4C) / 30.0f;
        r = D_00222ACC;
        g = D_00222ACD;
        b = D_00222ACE;
        a = D_00222AD0;
        x = D_00222AD4;
        y = D_00222AD8;
        z = D_00222ADC;
        r += (255.0f - r) * t;
        g += (255.0f - g) * t;
        b += (255.0f - b) * t;
        a += (0.0f - a) * t;
        D_0023FE40.w250 = (s32)r;
        D_0023FE40.w254 = (s32)g;
        D_0023FE40.w258 = (s32)b;
        *(f32 *)&D_0023FE40.w228 = a;
        y += (255.0f - y) * t;
        z += (100.0f - z) * t;
        x += (*(f32 *)(obj + 0x48) * 1024.0f * 0.4f - x) * t;
        D_0023FE40.f238 = y;
        D_0023FE40.f23C = z;
        D_0023FE40.f22C = x;
        func_00546B38();
    }
}
