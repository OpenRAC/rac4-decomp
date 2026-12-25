#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; u8 pE[6]; s32 f14; } Img;
typedef struct {
    u8 *f0; u8 *f4; u8 p8[0xC]; s32 f14; s32 f18; u8 p1C[0x10]; s32 f2C; u8 p30[0xC]; s32 f3C;
    u8 p40[0xC]; s32 f4C; s32 f50;
} Tex;
extern void fill_words(void *, s32, s32);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_00126E20(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 func_00131A08(s32, s32);

/* Uploads an image and its palette to GS memory at the given addresses and fills in the TEX0 register entry for it. */
void func_00439DE0(Img *image, unsigned long *tex_registers, s32 texture_address, s32 palette_address) {
    Tex params;
    u8 buf[0x60];
    s32 w, height, lz, lz2, palette_block;
    fill_words(&params, 0, sizeof(params));
    params.f0 = (u8 *)image + 0x20;
    if (image->f14 == 0) params.f14 = 0x400; else params.f14 = 0x200;
    w = *(s32 *)((u8 *)image + 8);
    height = *(s32 *)((u8 *)image + 0xC);
    lz = plzcw_asm(w);
    params.f4C = 30 - lz;
    lz2 = plzcw_asm(height);
    params.f50 = 30 - lz2;
    params.f4 = (u8 *)image + (params.f14 + 0x20);
    params.f18 = w * height;
    palette_block = palette_address >> 8;
    func_00138E08(buf, palette_block, 1, image->f14, 0, 0, 0x10, 0x10);
    func_00126E20(0);
    sceGsExecLoadImage(buf, params.f0);
    func_00131A08(0, 0);
    params.f2C = texture_address >> 8;
    {
        s32 width = *(s32 *)((u8 *)image + 8) >> 6;
        params.f3C = width > 0 ? width : 1;
    }
    func_00138E08(buf, params.f2C, params.f3C, 0x1B, 0, 0, image->h8, image->hC);
    func_00126E20(0);
    sceGsExecLoadImage(buf, params.f4);
    func_00131A08(0, 0);
    tex_registers[0] = ((unsigned long)params.f2C << 0) | ((unsigned long)params.f3C << 14) | ((unsigned long)0x1B << 20)
        | ((unsigned long)params.f4C << 26) | ((unsigned long)params.f50 << 30) | ((unsigned long)1 << 34)
        | ((unsigned long)0 << 35) | ((unsigned long)palette_block << 37) | ((unsigned long)image->f14 << 51)
        | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) | ((unsigned long)4 << 61);
    tex_registers[1] = 1;
    tex_registers[2] = 0;
}
