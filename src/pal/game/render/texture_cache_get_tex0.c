#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct TextureCacheEntry {
    u64 tex0;
    u16 pixel_offset;
    u16 palette_offset;
    u8 log_width;
    u8 log_height;
    s16 pixel_format;
} TextureCacheEntry;

typedef struct TextureUpload {
    u8 *palette_data;
    u8 f4;
    u8 f5;
    s16 palette_block;
    u8 *pixel_data;
    u8 fC;
    u8 log_height;
    s16 texture_block;
} TextureUpload;

extern TextureCacheEntry texture_cache_entries[];
extern TextureUpload texture_upload_queue[];
extern s32 vram_alloc_ptr;
extern s32 texture_vram_reserved_size;
extern s32 texture_upload_count;
extern u8 *D_0022130C__pal;
extern u64 texture_get_special_tex0(s32);

/* Returns the 64-bit texture setup word of entry idx, allocating its texture and palette area on first use. */
u64 texture_cache_get_tex0(s32 idx) {
    s32 w;
    s32 cbp;
    s32 tbp;
    s32 n;

    if (idx < 0) {
        return texture_get_special_tex0(idx);
    }
    if (texture_cache_entries[idx].tex0 == 0) {
        w = texture_cache_entries[idx].log_width - 6;
        if (w < 0) {
            w = 0;
        }
        cbp = vram_alloc_ptr >> 8;
        vram_alloc_ptr += 0x400;
        tbp = vram_alloc_ptr >> 8;
        vram_alloc_ptr += 1 << (texture_cache_entries[idx].log_width + texture_cache_entries[idx].log_height);
        texture_cache_entries[idx].tex0 = (u64)tbp | ((u64)(1 << w) << 14) | ((u64)texture_cache_entries[idx].pixel_format << 20) |
                             ((u64)texture_cache_entries[idx].log_width << 26) | ((u64)texture_cache_entries[idx].log_height << 30) | ((u64)1 << 34) |
                             ((u64)cbp << 37) | ((u64)4 << 61);
        if (vram_alloc_ptr > 0x400000 - texture_vram_reserved_size) {
            return texture_cache_entries[idx].tex0;
        }
        n = texture_upload_count;
        if (n < 0x40) {
            texture_upload_queue[n].palette_data = D_0022130C__pal + (texture_cache_entries[idx].palette_offset << 6);
            texture_upload_queue[n].f4 = 0;
            texture_upload_queue[n].f5 = 0x93;
            texture_upload_queue[n].palette_block = cbp;
            texture_upload_queue[n].pixel_data = D_0022130C__pal + (texture_cache_entries[idx].pixel_offset << 6);
            texture_upload_queue[n].fC = texture_cache_entries[idx].log_width;
            texture_upload_queue[n].log_height = texture_cache_entries[idx].log_height;
            texture_upload_queue[n].texture_block = tbp;
            texture_upload_count = n + 1;
        }
    }
    return texture_cache_entries[idx].tex0;
}
