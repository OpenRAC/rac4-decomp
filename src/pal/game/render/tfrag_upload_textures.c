#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* Reference: OpenRAC/OpenRAC@73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde
 * OpenRAC/games/rac3/ntsc/src/frontbin/3C9888.c func_003C99D0.
 * Independently reconstructed from RAC4 PAL retail. */

extern u32 *display_list_cursor, *tfrag_texture_upload_tag;
extern s32 vram_alloc_ptr, tfrag_texture_peak_address;
extern void tfrag_mark_visible_textures(void), dma_add_texture_flush_ref(void);
extern s32 tfrag_add_texture_uploads(s32);
/* Uploads the terrain textures: links a side chain into the DMA list, fills it, and keeps the
   largest amount of texture memory used. */
void tfrag_upload_textures(void)
{
    u32 *saved = display_list_cursor;
    s32 size;
    display_list_cursor += 4;
    tfrag_texture_upload_tag[0] = 0x20000000;
    tfrag_texture_upload_tag[1] = (u32)display_list_cursor;
    tfrag_texture_upload_tag[2] = 0;
    tfrag_texture_upload_tag[3] = 0;
    tfrag_mark_visible_textures();
    size = tfrag_add_texture_uploads(vram_alloc_ptr);
    dma_add_texture_flush_ref();
    if (tfrag_texture_peak_address < size)
        tfrag_texture_peak_address = size;
    display_list_cursor[0] = 0x20000000;
    display_list_cursor[1] = (u32)(tfrag_texture_upload_tag + 4);
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0;
    display_list_cursor += 4;
    saved[0] = 0x20000000;
    saved[1] = (u32)display_list_cursor;
    saved[2] = 0;
    saved[3] = 0;
}
