/* Adapted for US frontbin from VP's PAL src/pal/frontbin/frontend_texture_bank_load.c at ec89788b. */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/frontbin.h"
#include "names/resident_data.h"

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

typedef struct DiscFileTable {
    u8 pad0[0x9AC];
    s32 base_sector;
    Ent list[20];
} DiscFileTable;

typedef struct Regs {
    u64 tex0;
    u64 a;
    u64 b;
} Regs;

extern u8 streamed_bank_state_full[];
extern s32 vram_layout[];
extern DiscFileTable disc_file_table;
extern u64 frontend_texture_registers[];
u8 D_FB_0021F080[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

extern void func_FB_004E64C0(s32 mask);
extern s32 func_FB_00488978(s32 a0);
extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache(s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern void graphics_wait_paths_idle(s32, s32);
extern void func_FB_00461E68(void *, s32, u8 *, s32);

/* Loads texture bank id into slot which (0 or 1) of `streamed_bank_state_full`: records id, reads the bank head listed in
 * `disc_file_table`, uploads each CLUT and image to GS memory, writes one TEX0 word per image to the slot and to
 * `frontend_texture_registers` (with two constant words), then reads the bank body and passes it to func_FB_00461E68. */
void frontend_texture_bank_load(s32 id, s32 which)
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
        u8 *t = streamed_bank_state_full;
        s32 *p = vram_layout;

        bundle = *(s32 **)(t + 4);
        out = (u64 *)(t + 0x10);
        countp = (s32 *)(t + 8);
        tbp = p[12];
        cbp = p[6];
        *(s32 *)t = id;
    } else {
        u8 *t = streamed_bank_state_full;
        s32 *p = vram_layout;

        bundle = *(s32 **)(t + 0x24);
        out = (u64 *)(t + 0x30);
        countp = (s32 *)(t + 0x28);
        tbp = p[13];
        *(s32 *)(t + 0x20) = id;
        cbp = p[7];
    }
    func_FB_004E64C0(1);
    func_FB_00488978(1);
    disc_read_wait(1);
    disc_read_blocking(0, (u32)bundle, disc_file_table.list[id].headOff + disc_file_table.base_sector, disc_file_table.list[id].headSize,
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

        sce_gs_set_def_load_image(gs, cbp8, 1, 0, 0, 0, 16, 16);
        flush_cache(0);
        tbp8 = tbp >> 8;
        sceGsExecLoadImage(gs, (u64 *)clut);
        cbp += 0x400;
        offp++;
        graphics_wait_paths_idle(0, 0);
        tbw = img->width >> 6;
        lw = 30 - plzcw_asm(img->width);
        if (tbw <= 0) {
            tbw = 1;
        }
        sce_gs_set_def_load_image(gs, tbp8, tbw, 0x1B, 0, 0, img->width, img->height);
        flush_cache(0);
        sceGsExecLoadImage(gs, (u64 *)img->pixels);
        graphics_wait_paths_idle(0, 0);
        tex0 = (u64)tbp8 | ((u64)tbw << 14) | ((u64)0x1B << 20) | ((u64)lw << 26) | ((u64)lw << 30)
             | ((u64)1 << 34) | ((u64)cbp8 << 37) | ((u64)4 << 61);
        out[i] = tex0;
        ((Regs *)frontend_texture_registers)[i].tex0 = tex0;
        frontend_texture_registers[i * 3 + 1] = 0xFFA0000000E0;
        frontend_texture_registers[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    disc_read_wait(1);
    disc_read_blocking(0, (u32)bundle, disc_file_table.list[id].off + disc_file_table.base_sector, disc_file_table.list[id].size, 0, 0, 0);
    func_FB_00461E68(bundle, 0, D_FB_0021F080, -1);
}
