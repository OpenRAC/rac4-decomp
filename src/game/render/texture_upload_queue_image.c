#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 *display_list_cursor;
extern s32 vram_alloc_ptr;
extern u8 texture_upload_packet_template[];
extern void copy_aligned(void *, void *, s32);
extern void dma_add_texture_flush_ref(void);

/* Queues the upload of a texture of the given size and format into the next free VRAM and returns its block address.
   quadwords is read before it is set for any other format, as on the disc. */
s32 texture_upload_queue_image(s32 src, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    s32 quadwords;
    s32 vram_addr;
    s32 block;
    u8 *packet;

    vram_addr = 1;
    if (buffer_width < 0) buffer_width = 0;
    copy_aligned(display_list_cursor, texture_upload_packet_template, 0x70);
    buffer_width = vram_addr << buffer_width;
    switch (psm) {
        case 0x14:
            quadwords = (vram_addr << (width_log2 + height_log2)) >> 5;
            break;
        case 0x13:
            quadwords = (vram_addr << (width_log2 + height_log2)) >> 4;
            break;
        case 2:
            quadwords = (vram_addr << (width_log2 + height_log2)) >> 3;
            break;
        case 0:
            quadwords = (vram_addr << (width_log2 + height_log2)) >> 2;
            break;
    }
    vram_addr = vram_alloc_ptr;
    block = vram_addr >> 8;
    vram_alloc_ptr = vram_addr + (quadwords << 4);
    packet = display_list_cursor;
    *(u8 *)(packet + 0x26) = buffer_width;
    *(u8 *)(packet + 0x27) = psm;
    *(s32 *)(packet + 0x64) = src;
    *(s16 *)(packet + 0x24) = block;
    *(s32 *)(packet + 0x30) = 1 << width_log2;
    *(s32 *)(packet + 0x34) = 1 << height_log2;
    *(s32 *)(packet + 0x50) = quadwords | 0x8000;
    *(s32 *)(packet + 0x60) = quadwords | 0x30000000;
    *(s32 *)(packet + 0x6C) = quadwords | 0x50000000;
    display_list_cursor = display_list_cursor + 0x70;
    dma_add_texture_flush_ref();
    return block;
}
