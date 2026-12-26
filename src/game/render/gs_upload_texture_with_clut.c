#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
typedef struct { u8 p0[8]; s16 width; u8 pA[2]; s16 height; u8 pE[6]; s32 palette_format; } TextureImage;
typedef struct {
    u8 *palette_data; u8 *pixel_data; u8 p8[0xC]; s32 palette_bytes; s32 pixel_count; u8 p1C[0x10]; s32 texture_block; u8 p30[0xC]; s32 buffer_width;
    u8 p40[0xC]; s32 log_width; s32 log_height;
} TextureUploadParams;
extern void fill_words(void *, s32, s32);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 graphics_wait_paths_idle(s32, s32);

/* Uploads an image and its palette to GS memory at the given addresses and fills in the TEX0 register entry for it. */
void gs_upload_texture_with_clut(TextureImage *image, unsigned long *tex_registers, s32 texture_address, s32 palette_address) {
    TextureUploadParams params;
    u8 buf[0x60];
    s32 w, height, lz, lz2, palette_block;
    fill_words(&params, 0, sizeof(params));
    params.palette_data = (u8 *)image + 0x20;
    if (image->palette_format == 0) params.palette_bytes = 0x400; else params.palette_bytes = 0x200;
    w = *(s32 *)((u8 *)image + 8);
    height = *(s32 *)((u8 *)image + 0xC);
    lz = plzcw_asm(w);
    params.log_width = 30 - lz;
    lz2 = plzcw_asm(height);
    params.log_height = 30 - lz2;
    params.pixel_data = (u8 *)image + (params.palette_bytes + 0x20);
    params.pixel_count = w * height;
    palette_block = palette_address >> 8;
    sce_gs_set_def_load_image(buf, palette_block, 1, image->palette_format, 0, 0, 0x10, 0x10);
    flush_cache(0);
    sceGsExecLoadImage(buf, params.palette_data);
    graphics_wait_paths_idle(0, 0);
    params.texture_block = texture_address >> 8;
    {
        s32 width = *(s32 *)((u8 *)image + 8) >> 6;
        params.buffer_width = width > 0 ? width : 1;
    }
    sce_gs_set_def_load_image(buf, params.texture_block, params.buffer_width, 0x1B, 0, 0, image->width, image->height);
    flush_cache(0);
    sceGsExecLoadImage(buf, params.pixel_data);
    graphics_wait_paths_idle(0, 0);
    tex_registers[0] = ((unsigned long)params.texture_block << 0) | ((unsigned long)params.buffer_width << 14) | ((unsigned long)0x1B << 20)
        | ((unsigned long)params.log_width << 26) | ((unsigned long)params.log_height << 30) | ((unsigned long)1 << 34)
        | ((unsigned long)0 << 35) | ((unsigned long)palette_block << 37) | ((unsigned long)image->palette_format << 51)
        | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) | ((unsigned long)4 << 61);
    tex_registers[1] = 1;
    tex_registers[2] = 0;
}
