#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* Control-flow reference: OpenRAC/OpenRAC 73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde,
 * games/rac3/ntsc/src/frontbin/3BDAC0.c:func_003BDEA8.
 * Reconstructed against RAC4 PAL retail; all address targets audited. */
typedef struct {
    u8 pad[0xB];
    u8 dimensions;
    u8 padC[0x14];
    u8 *data;
} Data;
typedef struct {
    u8 pad[0x24];
    Data *data;
} Object;
typedef struct {
    u32 *packet;
    u32 taggedObject;
} Entry;
extern Entry *moby_palette_upload_cursor;
extern Entry moby_palette_upload_list[];
extern u8 *display_list_cursor;
extern u8 moby_palette_upload_packet[], gs_texture_flush_packet[];
extern void mem_copy_quadword_pairs(void *, const void *, s32);
void moby_upload_palettes(void)
{
    u32 *header;
    Entry *entry;
    if (moby_palette_upload_cursor == moby_palette_upload_list)
        return;
    header = (u32 *)display_list_cursor;
    display_list_cursor = (u8 *)(header + 4);
    for (entry = moby_palette_upload_list; entry < moby_palette_upload_cursor; entry++) {
        u32 *packet = entry->packet;
        u32 value = entry->taggedObject;
        Object *object;
        Data *data;
        s32 width, height, index;
        u8 *base;
        s32 i;
        packet[0] = 0x20000000;
        index = value & 15;
        object = (Object *)(value & ~15);
        packet[1] = (u32)display_list_cursor;
        packet[3] = 0x11000000;
        data = object->data;
        height = data->dimensions >> 4;
        width = data->dimensions & 15;
        base = data->data - ((width * height) << 10) - 16;
        for (i = 0; i < height; i++) {
            s16 value = ((s16 *)base)[i];
            mem_copy_quadword_pairs(display_list_cursor, moby_palette_upload_packet, 0x70);
            *(s16 *)(display_list_cursor + 0x24) = value;
            *(u8 **)(display_list_cursor + 0x64) = base + (index << 10) + 16 + ((i * width) << 10);
            display_list_cursor = display_list_cursor + 0x70;
        }
        ((u32 *)display_list_cursor)[0] = 0x30000003;
        ((u32 *)display_list_cursor)[1] = (u32)gs_texture_flush_packet;
        ((u32 *)display_list_cursor)[2] = 0;
        ((u32 *)display_list_cursor)[3] = 0x50000003;
        display_list_cursor += 0x10;
        ((u32 *)display_list_cursor)[0] = 0x20000000;
        ((u32 *)display_list_cursor)[1] = (u32)(packet + 4);
        ((u32 *)display_list_cursor)[2] = 0;
        ((u32 *)display_list_cursor)[3] = 0;
        display_list_cursor = display_list_cursor + 0x10;
    }
    header[0] = 0x20000000;
    header[1] = (u32)display_list_cursor;
    header[2] = 0;
    header[3] = 0;
}
