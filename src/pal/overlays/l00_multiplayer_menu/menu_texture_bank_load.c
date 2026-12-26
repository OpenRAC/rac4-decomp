#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
    Ent texture_banks[20];
} DiscFileTable;

typedef struct Regs {
    u64 tex0;
    u64 a;
    u64 b;
} Regs;

extern u8 streamed_bank_state_full[];
extern s32 vram_layout_pal[];
extern DiscFileTable disc_file_table_pal;
extern u64 menu_texture_registers[];
u8 D_0021EA00__pal[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

extern void packet_wait_flags(s32 mask);
extern s32 disc_read_wait_update_streams(s32 a0);
extern void disc_read_wait_ntsc(s32 repeat);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache(s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern void graphics_wait_paths_idle(s32, s32);
extern void moby_class_relocate(void *, s32, u8 *, s32);

/* Loads texture bank id into slot which (0 or 1) of `streamed_bank_state_full`: records id, reads the bank head listed in
 * `disc_file_table_pal`, uploads each CLUT and image to GS memory, writes one TEX0 word per image to the slot and to
 * `menu_texture_registers` (with two constant words), then reads the bank body and passes it to `moby_class_relocate`. */
void menu_texture_bank_load(s32 bank, s32 slot)
{
    u64 gs[12];
    s32 *countp;
    u64 *out;
    s32 tbp;
    s32 *bundle;
    s32 cbp;
    s32 *offp;
    s32 i;

    if (slot == 0) {
        u8 *t = streamed_bank_state_full;
        s32 *p = vram_layout_pal;

        bundle = *(s32 **)(t + 4);
        out = (u64 *)(t + 0x10);
        countp = (s32 *)(t + 8);
        tbp = p[12];
        cbp = p[6];
        *(s32 *)t = bank;
    } else {
        u8 *t = streamed_bank_state_full;
        s32 *p = vram_layout_pal;

        bundle = *(s32 **)(t + 0x24);
        out = (u64 *)(t + 0x30);
        countp = (s32 *)(t + 0x28);
        tbp = p[13];
        *(s32 *)(t + 0x20) = bank;
        cbp = p[7];
    }
    packet_wait_flags(1);
    disc_read_wait_update_streams(1);
    disc_read_wait_ntsc(1);
    disc_read_blocking(0, (u32)bundle, disc_file_table_pal.texture_banks[bank].headOff + disc_file_table_pal.base_sector, disc_file_table_pal.texture_banks[bank].headSize,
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
        ((Regs *)menu_texture_registers)[i].tex0 = tex0;
        menu_texture_registers[i * 3 + 1] = 0xFFA0000000E0;
        menu_texture_registers[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    disc_read_wait_ntsc(1);
    disc_read_blocking(0, (u32)bundle, disc_file_table_pal.texture_banks[bank].off + disc_file_table_pal.base_sector, disc_file_table_pal.texture_banks[bank].size, 0, 0, 0);
    moby_class_relocate(bundle, 0, D_0021EA00__pal, -1);
}
