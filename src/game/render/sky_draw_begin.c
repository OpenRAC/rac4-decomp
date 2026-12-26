/* cflags: -O2 -G8 */
#include "common.h"

#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 *display_list_cursor;
extern s32 vram_alloc_base;
extern u8 *sky_draw_section_tag;
extern s32 vram_alloc_ptr;
extern s32 texture_upload_count;
extern u8 *sprite_state;

/* Reserves a DMA tag in the display list, records the video memory allocation pointer and clears
   the upload flag words of the sky. */
void sky_draw_begin(void) {
    u8 *cursor;
    s32 vram_base;
    int i;

    cursor = display_list_cursor;
    vram_base = vram_alloc_base;
    sky_draw_section_tag = cursor;
    cursor += 16;
    vram_alloc_ptr = vram_base;
    display_list_cursor = cursor;
    texture_upload_count = 0;
    for (i = 0; i < *(s16 *)(sprite_state + 0xC); i++) {
        *(s64 *)(*(u8 **)(sprite_state + 0x10) + i * 16) = 0;
    }
}
