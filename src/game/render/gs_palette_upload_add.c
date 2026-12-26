#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *display_list_cursor;
extern u8 gs_palette_upload_packet[];
extern u8 gs_texture_flush_packet[];
extern void copy_aligned(void *, const void *, u32);

/* Appends the packets that upload a palette to the given video memory address. */
void gs_palette_upload_add(s32 vram_address, const void *palette)
{
    u8 *packet;

    copy_aligned(display_list_cursor, gs_palette_upload_packet, 0x70);
    packet = display_list_cursor;
    *(s16 *)(packet + 0x24) = vram_address >> 8;
    *(const void **)(packet + 0x64) = palette;
    display_list_cursor += 0x70;
    packet = display_list_cursor;
    *(u32 *)(packet + 0x0) = 0x30000003;
    *(u32 *)(packet + 0x4) = (u32)gs_texture_flush_packet;
    *(u32 *)(packet + 0x8) = 0;
    *(u32 *)(packet + 0xC) = 0x50000003;
    display_list_cursor += 0x10;
}
