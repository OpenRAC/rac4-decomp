#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/levels.h"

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

extern u8 D_001DFC60[];
extern s32 D_001DFCF0[];
extern Table D_001C2040;
extern void func_004E7830(s32 mask);
extern s32 func_00489C28(s32 a0);
extern void func_001634A8(s32 repeat);
extern u32 func_00163808(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_00126E20(s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern void func_00131A08(s32, s32);
extern void func_00462E80(void *, s32, u8 *, s32);

#define PAL_TEXTURE_INDEX_INITIALIZER { 0, 1, 2, 3, 4, 5, 6, 7 }

/* Reads the header of texture bank id from disc into the bundle buffer. */
static inline void read_texture_bank_header(s32 id, s32 *bundle)
{
    func_004E7830(1);
    func_00489C28(1);
    func_001634A8(1);
    func_00163808(0, (u32)bundle, D_001C2040.list[id].headOff + D_001C2040.x9AC, D_001C2040.list[id].headSize,
                  0, 0, 0);
}

/* Uploads the palette and pixels of one texture to GS memory and returns its TEX0 register
   value. */
static inline u64 upload_texture_bank_image(u64 *gs, TexImage *img, s32 tbp, s32 *clut_base, s32 **offset)
{
    u8 *clut = img->clut;
    s32 cbp8 = *clut_base >> 8;
    s32 tbp8;
    s32 tbw;
    s32 lw;

    func_00138E08(gs, cbp8, 1, 0, 0, 0, 16, 16);
    func_00126E20(0);
    tbp8 = tbp >> 8;
    sceGsExecLoadImage(gs, (u64 *)clut);
    *clut_base += 0x400;
    (*offset)++;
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
    return (u64)tbp8 | ((u64)tbw << 14) | ((u64)0x1B << 20) | ((u64)lw << 26) | ((u64)lw << 30)
         | ((u64)1 << 34) | ((u64)cbp8 << 37) | ((u64)4 << 61);
}

/* Reads the second part of texture bank id from disc and hands it on with the index list. */
static inline void finish_texture_bank(s32 id, s32 *bundle, u8 *indices)
{
    func_001634A8(1);
    func_00163808(0, (u32)bundle, D_001C2040.list[id].off + D_001C2040.x9AC, D_001C2040.list[id].size, 0, 0, 0);
    func_00462E80(bundle, 0, indices, -1);
}

extern u64 D_L07_00266360[];
u8 D_L07_0021E980[8] = PAL_TEXTURE_INDEX_INITIALIZER;

/* Loads texture bank id into slot 0 or 1 (which), uploading every image and storing its GS
   register values. */
void texture_bank_load_l07(s32 id, s32 slot)
{
    u64 gs[12];
    s32 *count_out;
    u64 *out;
    s32 tbp;
    s32 *bundle;
    s32 cbp;
    s32 *offset_ptr;
    s32 i;

if (slot == 0) {
        u8 *t = D_001DFC60;
        s32 *p = D_001DFCF0;

        bundle = *(s32 **)(t + 4);
        out = (u64 *)(t + 0x10);
        count_out = (s32 *)(t + 8);
        tbp = p[12];
        cbp = p[6];
        *(s32 *)t = id;
    } else {
        u8 *t = D_001DFC60;
        s32 *p = D_001DFCF0;

        bundle = *(s32 **)(t + 0x24);
        out = (u64 *)(t + 0x30);
        count_out = (s32 *)(t + 0x28);
        tbp = p[13];
        *(s32 *)(t + 0x20) = id;
        cbp = p[7];
    }
    read_texture_bank_header(id, bundle);
    offset_ptr = bundle;
    *count_out = *offset_ptr++;
    for (i = 0; i < *count_out;) {
        TexImage *img = (TexImage *)((u8 *)bundle + *offset_ptr);
        u64 tex0 = upload_texture_bank_image(gs, img, tbp, &cbp, &offset_ptr);
        out[i] = tex0;
        ((Regs *)D_L07_00266360)[i].tex0 = tex0;
        D_L07_00266360[i * 3 + 1] = 0xFFA0000000E0;
        D_L07_00266360[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    finish_texture_bank(id, bundle, D_L07_0021E980);
}
