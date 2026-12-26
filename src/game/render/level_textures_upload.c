#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 vram_layout[];
extern s32 vram_alloc_ptr, vram_alloc_base;
typedef struct { u8 pad[0x3EDC]; s32 vram_start; } Gs;
extern Gs rain_state;
extern u64 D_003D8360[];
extern s32 sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern s32 flush_cache(s32);
extern s32 sceGsExecLoadImage(u64 *, u64 *);
extern s32 graphics_wait_paths_idle(s32, s32);

/* Uploads textures from base to GS memory: image_count entries (8-bit, 16-bit or 32-bit, chosen by
 * the entry's pixel format) at consecutive blocks, then indexed_count PSMT8H images from a second
 * VRAM base, and last a small fixed 32-bit image. Each entry is four words: format,
 * height << 16 | width and two data offsets. */
void level_textures_upload(u8 *base, s32 image_count, s32 indexed_count, s32 *entry) {
    u8 buf[0x60];
    s32 vram_start, high_vram, i, j;

    vram_start = vram_layout[11];
    vram_alloc_ptr = vram_start;
    vram_alloc_base = vram_start;
    for (i = 0; i < image_count; i++, entry += 4) {
        u8 *pixels = base + entry[3];
        s32 width = entry[1] & 0xFFFF;
        s32 height = entry[1] >> 16;
        s32 vram_addr = vram_alloc_ptr;
        if (entry[0] == 0x13) {
            s32 one = 1;
            s32 t = width >> 6;
            s32 size;
            if (t == 0) t = one;
            sce_gs_set_def_load_image(buf, vram_addr >> 8, t, 0x13, 0, 0, width, height);
            size = width * height;
            if (size <= 0xFF) size = 0x100;
            vram_alloc_ptr += size;
        } else if (entry[0] == 2) {
            sce_gs_set_def_load_image(buf, vram_addr >> 8, 1, 2, 0, 0, 0x10, 0x10);
            vram_alloc_ptr += 0x200;
        } else if (entry[0] == 0) {
            sce_gs_set_def_load_image(buf, vram_addr >> 8, 1, 0, 0, 0, 0x10, 0x10);
            vram_alloc_ptr += 0x400;
        }
        flush_cache(0);
        sceGsExecLoadImage((u64 *)buf, (u64 *)pixels);
        graphics_wait_paths_idle(0, 0);
    }
    high_vram = vram_layout[17];
    vram_alloc_base = vram_alloc_ptr;
    if (indexed_count > 0) {
        j = indexed_count;
        do {
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            u8 *pixels = base + entry[2];
            s32 t = width >> 6;
            if (t == 0) t = 1;
            sce_gs_set_def_load_image(buf, high_vram >> 8, t, 0x1B, 0, 0, width, height);
            j--;
            entry += 4;
            high_vram += width * height * 4;
            flush_cache(0);
            sceGsExecLoadImage((u64 *)buf, (u64 *)pixels);
            graphics_wait_paths_idle(0, 0);
        } while (j != 0);
    }
    vram_start = vram_alloc_ptr;
    rain_state.vram_start = vram_start;
    sce_gs_set_def_load_image(buf, vram_start >> 8, 1, 0, 0, 0, 8, 8);
    vram_alloc_ptr += 0x100;
    flush_cache(0);
    sceGsExecLoadImage((u64 *)buf, D_003D8360);
    graphics_wait_paths_idle(0, 0);
    vram_alloc_base = vram_alloc_ptr;
}
