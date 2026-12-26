#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_04.h"
#include "names/levels.h"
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
extern void packet_wait_flags(s32 mask);
extern s32 disc_read_wait_update_streams(s32 a0);
extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache(s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern void graphics_wait_paths_idle(s32, s32);
extern void moby_class_relocate(void *, s32, u8 *, s32);

#define PAL_TEXTURE_INDEX_INITIALIZER { 0, 1, 2, 3, 4, 5, 6, 7 }

/* Reads the header of texture bank `id` from disc into the buffer and waits for it. */
static inline void read_texture_bank_header(s32 id, s32 *bundle)
{
    packet_wait_flags(1);
    disc_read_wait_update_streams(1);
    disc_read_wait(1);
    disc_read_blocking(0, (u32)bundle, disc_file_table.list[id].headOff + disc_file_table.base_sector, disc_file_table.list[id].headSize,
                  0, 0, 0);
}

/* Uploads an image's 256-color palette and its 8-bit pixels to GS memory, advances the palette
   address and offset cursor, and returns the TEX0 value that selects the texture. */
static inline u64 upload_texture_bank_image(u64 *gs, TexImage *img, s32 tbp, s32 *clut_base, s32 **offset)
{
    u8 *clut = img->clut;
    s32 cbp8 = *clut_base >> 8;
    s32 tbp8;
    s32 tbw;
    s32 lw;

    sce_gs_set_def_load_image(gs, cbp8, 1, 0, 0, 0, 16, 16);
    flush_cache(0);
    tbp8 = tbp >> 8;
    sceGsExecLoadImage(gs, (u64 *)clut);
    *clut_base += 0x400;
    (*offset)++;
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
    return (u64)tbp8 | ((u64)tbw << 14) | ((u64)0x1B << 20) | ((u64)lw << 26) | ((u64)lw << 30)
         | ((u64)1 << 34) | ((u64)cbp8 << 37) | ((u64)4 << 61);
}

/* Reads the full data of texture bank `id` from disc and passes it on with the palette index
   table. */
static inline void finish_texture_bank(s32 id, s32 *bundle, u8 *indices)
{
    disc_read_wait(1);
    disc_read_blocking(0, (u32)bundle, disc_file_table.list[id].off + disc_file_table.base_sector, disc_file_table.list[id].size, 0, 0, 0);
    moby_class_relocate(bundle, 0, indices, -1);
}

extern u64 texture_bank_gs_registers[];
u8 D_L04_0021E980[8] = PAL_TEXTURE_INDEX_INITIALIZER;

/* Loads texture bank `id` from disc into buffer 0 or 1, uploads each image and its palette to GS
   memory and records one TEX0 value per image in the buffer's table and in a register packet
   list. */
void texture_bank_load_l04(s32 id, s32 slot)
{
    u64 gs[12];
    s32 *image_count;
    u64 *tex0_table;
    s32 texture_address;
    s32 *bank;
    s32 palette_address;
    s32 *offset;
    s32 i;

if (slot == 0) {
        u8 *t = streamed_bank_state_full;
        s32 *p = vram_layout;

        bank = *(s32 **)(t + 4);
        tex0_table = (u64 *)(t + 0x10);
        image_count = (s32 *)(t + 8);
        texture_address = p[12];
        palette_address = p[6];
        *(s32 *)t = id;
    } else {
        u8 *t = streamed_bank_state_full;
        s32 *p = vram_layout;

        bank = *(s32 **)(t + 0x24);
        tex0_table = (u64 *)(t + 0x30);
        image_count = (s32 *)(t + 0x28);
        texture_address = p[13];
        *(s32 *)(t + 0x20) = id;
        palette_address = p[7];
    }
    read_texture_bank_header(id, bank);
    offset = bank;
    *image_count = *offset++;
    for (i = 0; i < *image_count;) {
        TexImage *img = (TexImage *)((u8 *)bank + *offset);
        u64 tex0 = upload_texture_bank_image(gs, img, texture_address, &palette_address, &offset);
        tex0_table[i] = tex0;
        ((Regs *)texture_bank_gs_registers)[i].tex0 = tex0;
        texture_bank_gs_registers[i * 3 + 1] = 0xFFA0000000E0;
        texture_bank_gs_registers[i * 3 + 2] = 0x40000400004000;
        texture_address += img->width * img->height * 4;
        i++;
    }
    finish_texture_bank(id, bank, D_L04_0021E980);
}
