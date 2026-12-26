/* cflags: -fno-schedule-insns */
/* Reference: OpenRAC/rac2-decomp @ 99f35ac2c084fc59cdf3d631f8f960a825e7a49c; func_002E3820 (src/game/002E3820-rc2.c).
 * Independently reconstructed and checked against RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern u8 *display_list_cursor;
extern u8 *sky_skip_dma_tag;
extern u8 *sky_draw_section_tag;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern void texture_uploads_write_chain(void);
extern u8 *dma_add_texture_flush_ref(void);

/* Closes the sky part of the display list: links the reserved tag around the uploads and
   restores the video memory allocation pointer. */
/* PAL retail reconstruction; related command-chain algorithm is RAC2
 * 002E3820, src/game/002E3820-rc2.c. */
void sky_draw_end(void)
{
    s32 tag;
    u8 *tag_ptr;

    sky_skip_dma_tag = display_list_cursor;
    tag = 0x20000000;
    display_list_cursor += 16;
    *(s32 *)sky_draw_section_tag = tag;
    tag_ptr = sky_draw_section_tag;
    *(u8 **)(tag_ptr + 4) = display_list_cursor;
    *(s32 *)(sky_draw_section_tag + 8) = 0;
    *(s32 *)(sky_draw_section_tag + 12) = 0;
    texture_uploads_write_chain();
    dma_add_texture_flush_ref();
    *(s32 *)display_list_cursor = tag;
    *(u8 **)(display_list_cursor + 4) = sky_draw_section_tag + 16;
    *(s32 *)(display_list_cursor + 8) = 0;
    *(s32 *)(display_list_cursor + 12) = 0;
    display_list_cursor += 16;
    *(s32 *)sky_skip_dma_tag = tag;
    *(u8 **)(sky_skip_dma_tag + 4) = display_list_cursor;
    *(s32 *)(sky_skip_dma_tag + 8) = 0;
    *(s32 *)(sky_skip_dma_tag + 12) = 0;
    vram_alloc_ptr = vram_alloc_base;
}
