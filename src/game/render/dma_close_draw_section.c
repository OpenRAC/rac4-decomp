/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *display_list_cursor;
extern u8 *dma_section_end_tag;
extern u8 *texture_upload_section_tag;
extern void texture_uploads_write_chain(void);
extern u8 *dma_add_texture_flush_ref(void);

/* Closes the upload section: links the tag slot reserved at the start of the frame to the
   uploads queued now and back again, so they run first. */
void dma_close_draw_section(void)
{
    s32 tag;
    u8 *packet;

    dma_section_end_tag = display_list_cursor;
    tag = 0x20000000;
    display_list_cursor += 16;
    *(s32 *)texture_upload_section_tag = tag;
    packet = texture_upload_section_tag;
    *(u8 **)(packet + 4) = display_list_cursor;
    *(s32 *)(texture_upload_section_tag + 8) = 0;
    *(s32 *)(texture_upload_section_tag + 12) = 0;
    texture_uploads_write_chain();
    dma_add_texture_flush_ref();
    *(s32 *)display_list_cursor = tag;
    *(u8 **)(display_list_cursor + 4) = texture_upload_section_tag + 16;
    *(s32 *)(display_list_cursor + 8) = 0;
    *(s32 *)(display_list_cursor + 12) = 0;
    display_list_cursor += 16;
    *(s32 *)dma_section_end_tag = tag;
    *(u8 **)(dma_section_end_tag + 4) = display_list_cursor;
    *(s32 *)(dma_section_end_tag + 8) = 0;
    *(s32 *)(dma_section_end_tag + 12) = 0;
}
