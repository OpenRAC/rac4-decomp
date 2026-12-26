#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern u32 *display_list_cursor;

extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);

/* Appends the DMA packets that upload a 32-bit texture in 32-line pieces and returns the texture
   register value (TEX0) that describes it. */
u64 texture_add_upload(u8 *pixels, s32 vram_address, s32 width, s32 height)
{
    s32 size;
    s32 log_width;
    s32 log_height;
    s32 chunk_bytes;
    s32 offset;

    log_width = 30 - plzcw_asm(width);
    log_height = 30 - plzcw_asm(height);
    if (width & (width - 1)) {
        log_width++;
    }
    if (height & (height - 1)) {
        log_height++;
    }
    size = width * (height << 2);
    chunk_bytes = width << 7;
    size = (size + (chunk_bytes - 1)) & -chunk_bytes;
    for (offset = 0; size > 0; offset += chunk_bytes) {
        display_list_cursor[0] = 0x10000006;
        display_list_cursor[1] = 0;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000006;
        display_list_cursor += 4;
        sce_gs_set_def_load_image(display_list_cursor, (vram_address + offset) >> 8, width >> 6, 0, 0, 0, width, 32);
        display_list_cursor += 0x18;
        display_list_cursor[0] = (chunk_bytes >> 4) | 0x30000000;
        display_list_cursor[1] = (u32)(pixels + offset);
        display_list_cursor[2] = 0;
        display_list_cursor[3] = (chunk_bytes >> 4) | 0x50000000;
        display_list_cursor += 4;
        size -= chunk_bytes;
    }
    return (u64)(vram_address >> 8) | ((u64)(width >> 6) << 14) | ((u64)log_width << 26) | ((u64)log_height << 30)
         | ((u64)1 << 34);
}
