/* cflags: -O2 -G8 -fopt-stack -fno-rerun-loop-opt */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 offset;
    s32 size;
} Chunk;

typedef struct {
    u8 pad0[0x20];
    s32 hudOffset;
    s32 hudSize;
    Chunk banks[5];
} Archive;

typedef struct {
    s32 pad0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x54 - 0x14];
    s32 f54;
    s32 bank1_size;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[0x94 - 0x68];
    s32 bank0_block;
    s32 f98;
    s32 bank2_block;
    s32 bank3_block;
    s32 bank4_block;
} HudHeader;

typedef struct {
    u8 pad0[0xC];
    HudHeader *header;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} HudTextureTables;

extern Archive *level_core_data;
extern s32 hud_bank_sizes[];
extern HudTextureTables hud_texture_tables;
extern s32 memory_layout[];
extern char str_loaders_cpp[];
extern char str_hud_bank_0[];
extern char str_hud_bank_2[];
extern char str_hud_bank_3[];
extern char str_hud_bank_4[];
extern HudHeader *hud_buffer_alloc(s32, s32, char *, s32);
extern void mem_copy_quadword_pairs(void *, void *, s32);
extern void hud_bank_unpack(s32, s32);
extern s32 staging_buffer_add_block(void *, s32, s32, char *);
extern void hud_bank_upload_images(s32, s32, s32);
extern void flush_cache(s32);
extern void hud_bank_set_address(s32, HudHeader *);
extern void hud_vram_free(void);

/* Loads the HUD header from the level archive and its five texture banks. */
void hud_header_load_banks(void) {
    Archive *archive;
    HudHeader *hud;
    s32 bank;
    s32 header_size;
    s32 scratch;
    s32 *slots;

    archive = level_core_data;
    for (bank = 0; bank < 5; bank++) {
        hud_bank_sizes[bank] = (archive->banks[bank].size + 0x3F) & 0xFFFFFFC0;
    }
    header_size = (archive->hudSize + 0x3F) & 0xFFFFFFC0;
    slots = memory_layout;
    hud = hud_buffer_alloc(header_size, 0, str_loaders_cpp, 0x411);
    mem_copy_quadword_pairs(hud, (void *)(archive->hudOffset + (s32)archive), header_size);
    scratch = slots[4] + 0x30000;
    hud_texture_tables.header = hud;
    hud_texture_tables.f10 = (s32)hud + hud->f4;
    hud_texture_tables.f14 = (s32)hud + hud->f8;
    hud_texture_tables.f1C = (s32)hud + hud->fC;
    hud_texture_tables.f18 = (s32)hud + hud->f10;
    if (hud->f54) {
        u32 quadwords = (u32)((archive->banks[0].size + 0x3F) & 0xFFFFFFC0) >> 4;
        hud_bank_unpack(0, scratch);
        hud_texture_tables.header->bank0_block = staging_buffer_add_block((void *)(archive->banks[0].offset + (s32)archive), quadwords, quadwords, str_hud_bank_0);
        hud_bank_upload_images(0, scratch, 1);
    }
    if (hud_texture_tables.header->bank1_size) {
        HudHeader *buffer = hud_buffer_alloc(hud_texture_tables.header->bank1_size, 0, str_loaders_cpp, 0x43E);
        hud_bank_unpack(1, (s32)buffer);
        flush_cache(0);
        hud_bank_set_address(1, buffer);
    }
    if (hud_texture_tables.header->f5C) {
        s32 quadwords = (archive->banks[2].size + 0x3F) & 0xFFFFFFC0;
        quadwords = (u32)quadwords >> 4;
        hud_texture_tables.header->bank2_block = staging_buffer_add_block((void *)(archive->banks[2].offset + (s32)archive), quadwords, quadwords, str_hud_bank_2);
    }
    if (hud_texture_tables.header->f60) {
        s32 quadwords = (archive->banks[3].size + 0x3F) & 0xFFFFFFC0;
        quadwords = (u32)quadwords >> 4;
        hud_texture_tables.header->bank3_block = staging_buffer_add_block((void *)(archive->banks[3].offset + (s32)archive), quadwords, quadwords, str_hud_bank_3);
    }
    if (hud_texture_tables.header->f64) {
        s32 quadwords = (archive->banks[4].size + 0x3F) & 0xFFFFFFC0;
        quadwords = (u32)quadwords >> 4;
        hud_texture_tables.header->bank4_block = staging_buffer_add_block((void *)(archive->banks[4].offset + (s32)archive), quadwords, quadwords, str_hud_bank_4);
    }
    hud_vram_free();
}
