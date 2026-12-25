#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game_data.h"

typedef struct TexImage {
    s32 pad0[2];
    s32 width;
    s32 height;
    s32 pad10[4];
    u8 clut[0x400];
    u8 pixels[1];
} TexImage;

typedef struct Ent {
    s32 off;
    s32 size;
    s32 headOff;
    s32 headSize;
} Ent;

typedef struct Table {
    u8 pad0[0x9AC];
    s32 x9AC;
    Ent list[20];
} Table;

typedef struct Regs {
    u64 tex0;
    u64 a;
    u64 b;
} Regs;

extern u8 D_001DFCE0[];
extern s32 D_001DFD70[];
extern Table D_001C20C0;
extern u64 streamed_texture_regs[];
u8 D_0021F140[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

extern void func_004E7830(s32 mask);
extern s32 func_00489C28(s32 a0);
extern void func_001634A8(s32 repeat);
extern u32 func_00163808(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_00126E20(s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern void func_00131A08(s32, s32);
extern void func_004636C0(void *, s32, u8 *, s32);

/* Loads texture bank id into slot which (0 or 1) of D_001DFCE0: records id, reads the bank head listed in
 * D_001C20C0, uploads each CLUT and image to GS memory, writes one TEX0 word per image to the slot and to
 * `streamed_texture_regs` (with two constant words), then reads the bank body and passes it to func_004636C0. */
void func_004621D0(s32 id, s32 which)
{
    u64 gs[12];
    s32 *countp;
    u64 *out;
    s32 tbp;
    s32 *bundle;
    s32 cbp;
    s32 *offp;
    s32 i;

    if (which == 0) {
        u8 *t = D_001DFCE0;
        s32 *p = D_001DFD70;

        bundle = *(s32 **)(t + 4);
        out = (u64 *)(t + 0x10);
        countp = (s32 *)(t + 8);
        tbp = p[12];
        cbp = p[6];
        *(s32 *)t = id;
    } else {
        u8 *t = D_001DFCE0;
        s32 *p = D_001DFD70;

        bundle = *(s32 **)(t + 0x24);
        out = (u64 *)(t + 0x30);
        countp = (s32 *)(t + 0x28);
        tbp = p[13];
        *(s32 *)(t + 0x20) = id;
        cbp = p[7];
    }
    func_004E7830(1);
    func_00489C28(1);
    func_001634A8(1);
    func_00163808(0, (u32)bundle, D_001C20C0.list[id].headOff + D_001C20C0.x9AC, D_001C20C0.list[id].headSize,
                  0, 0, 0);
    offp = bundle;
    *countp = *offp++;
    for (i = 0; i < *countp;) {
        TexImage *img = (TexImage *)((u8 *)bundle + *offp);
        u8 *clut = img->clut;
        s32 cbp8 = cbp >> 8;
        s32 tbp8;
        s32 tbw;
        s32 lw;
        u64 tex0;

        func_00138E08(gs, cbp8, 1, 0, 0, 0, 16, 16);
        func_00126E20(0);
        tbp8 = tbp >> 8;
        sceGsExecLoadImage(gs, (u64 *)clut);
        cbp += 0x400;
        offp++;
        func_00131A08(0, 0);
        tbw = img->width >> 6;
        lw = 30 - plzcw_asm(img->width);
        if (tbw <= 0) {
            tbw = 1;
        }
        func_00138E08(gs, tbp8, tbw, 0x1B, 0, 0, img->width, img->height);
        func_00126E20(0);
        sceGsExecLoadImage(gs, (u64 *)img->pixels);
        func_00131A08(0, 0);
        tex0 = (u64)tbp8 | ((u64)tbw << 14) | ((u64)0x1B << 20) | ((u64)lw << 26) | ((u64)lw << 30)
             | ((u64)1 << 34) | ((u64)cbp8 << 37) | ((u64)4 << 61);
        out[i] = tex0;
        ((Regs *)streamed_texture_regs)[i].tex0 = tex0;
        streamed_texture_regs[i * 3 + 1] = 0xFFA0000000E0;
        streamed_texture_regs[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    func_001634A8(1);
    func_00163808(0, (u32)bundle, D_001C20C0.list[id].off + D_001C20C0.x9AC, D_001C20C0.list[id].size, 0, 0, 0);
    func_004636C0(bundle, 0, D_0021F140, -1);
}
