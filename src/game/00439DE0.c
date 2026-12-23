#include "common.h"
#include "vu0.h"
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; u8 pE[6]; s32 f14; } Img;
typedef struct {
    u8 *f0; u8 *f4; u8 p8[0xC]; s32 f14; s32 f18; u8 p1C[0x10]; s32 f2C; u8 p30[0xC]; s32 f3C;
    u8 p40[0xC]; s32 f4C; s32 f50;
} Tex;
extern void func_00453608(void *, s32, s32);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_00126E20(s32);
extern void func_00139130(void *, void *);
extern s32 func_00131A08(s32, s32);

/* Uploads an image and its palette to GS memory at the given addresses and fills in the TEX0 register entry for it. */
void func_00439DE0(Img *img, unsigned long *out, s32 tbp, s32 cbp) {
    Tex t;
    u8 buf[0x60];
    s32 w, h, lz, lz2, c;
    func_00453608(&t, 0, sizeof(t));
    t.f0 = (u8 *)img + 0x20;
    if (img->f14 == 0) t.f14 = 0x400; else t.f14 = 0x200;
    w = *(s32 *)((u8 *)img + 8);
    h = *(s32 *)((u8 *)img + 0xC);
    lz = plzcw_asm(w);
    t.f4C = 30 - lz;
    lz2 = plzcw_asm(h);
    t.f50 = 30 - lz2;
    t.f4 = (u8 *)img + (t.f14 + 0x20);
    t.f18 = w * h;
    c = cbp >> 8;
    func_00138E08(buf, c, 1, img->f14, 0, 0, 0x10, 0x10);
    func_00126E20(0);
    func_00139130(buf, t.f0);
    func_00131A08(0, 0);
    t.f2C = tbp >> 8;
    {
        s32 width = *(s32 *)((u8 *)img + 8) >> 6;
        t.f3C = width > 0 ? width : 1;
    }
    func_00138E08(buf, t.f2C, t.f3C, 0x1B, 0, 0, img->h8, img->hC);
    func_00126E20(0);
    func_00139130(buf, t.f4);
    func_00131A08(0, 0);
    out[0] = ((unsigned long)t.f2C << 0) | ((unsigned long)t.f3C << 14) | ((unsigned long)0x1B << 20)
        | ((unsigned long)t.f4C << 26) | ((unsigned long)t.f50 << 30) | ((unsigned long)1 << 34)
        | ((unsigned long)0 << 35) | ((unsigned long)c << 37) | ((unsigned long)img->f14 << 51)
        | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) | ((unsigned long)4 << 61);
    out[1] = 1;
    out[2] = 0;
}
