/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

void tfrag_mark_visible_textures(void);
s32 tfrag_add_texture_uploads(s32);
void dma_add_texture_flush_ref(void);
extern s32 vram_alloc_ptr;
extern s32 tfrag_texture_peak_address;
extern s32 *tfrag_texture_upload_tag;
extern s32 *display_list_cursor;

/* Uploads the terrain textures: links a side chain into the DMA list, fills it, and keeps the
   largest amount of texture memory used. */
void tfrag_upload_textures(void)
{
    s32 *link_tag;
    s32 used;

    link_tag = display_list_cursor;
    display_list_cursor = link_tag + 4;
    tfrag_texture_upload_tag[0] = 0x20000000;
    tfrag_texture_upload_tag[1] = (s32)display_list_cursor;
    tfrag_texture_upload_tag[2] = 0;
    tfrag_texture_upload_tag[3] = 0;
    tfrag_mark_visible_textures();
    used = tfrag_add_texture_uploads(vram_alloc_ptr);
    dma_add_texture_flush_ref();
    if (tfrag_texture_peak_address < used) {
        tfrag_texture_peak_address = used;
    }
    display_list_cursor[0] = 0x20000000;
    display_list_cursor[1] = (s32)(tfrag_texture_upload_tag + 4);
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0;
    display_list_cursor += 4;
    link_tag[0] = 0x20000000;
    link_tag[1] = (s32)display_list_cursor;
    link_tag[2] = 0;
    link_tag[3] = 0;
}
