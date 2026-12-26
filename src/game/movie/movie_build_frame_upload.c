#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u32 movie_frame_upload_packets[2];
extern s32 vram_frame_buffer_address[];
extern void dma_build_setup_chain(u32, s32);

/* Builds the DMA chain that uploads a decoded frame to video memory as 16 by 16 pixel blocks,
   ending with a link to the next chain. From rac3-decomp's func_L39_00608C08. */
void movie_build_frame_upload(void *packet, int pixels, int buffer_index, int width, int height)
{
    u8 *p = (u8 *)packet;
    int rows = width >> 4;
    int cols = height >> 4;
    int i, j;
    u32 *q;
    int off;
    unsigned long c00, c10, c18, c28, c38, c40;
    *(unsigned long *)(p + 0x00) = 0x10000003;
    *(unsigned long *)(p + 0x08) = 0;
    *(unsigned long *)(p + 0x10) = 0x1000000000000002UL;
    *(unsigned long *)(p + 0x18) = 0xE;
    *(unsigned long *)(p + 0x20) = ((unsigned long)((long)vram_frame_buffer_address[0] >> 8) << 32) | 0x8000000000000UL;
    *(unsigned long *)(p + 0x28) = 0x50;
    *(unsigned long *)(p + 0x30) = 0x1000000010UL;
    *(unsigned long *)(p + 0x38) = 0x52;
    p += 0x40;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            c00 = 0x10000004;
            c10 = 0x1000000000000002UL;
            c18 = 0xE;
            c28 = 0x51;
            c38 = 0x53;
            c40 = 0x0800000000000040UL;
            *(unsigned long *)(p + 0x00) = c00;
            *(unsigned long *)(p + 0x08) = 0;
            *(unsigned long *)(p + 0x10) = c10;
            *(unsigned long *)(p + 0x18) = c18;
            *(unsigned long *)(p + 0x20) = (((unsigned long)(i << 4)) << 32) | (((unsigned long)(j << 4)) << 48);
            *(unsigned long *)(p + 0x28) = c28;
            *(unsigned long *)(p + 0x30) = 0;
            *(unsigned long *)(p + 0x38) = c38;
            *(unsigned long *)(p + 0x40) = c40;
            *(unsigned long *)(p + 0x48) = 0;
            *(u32 *)(p + 0x50) = 0x30000040;
            *(u32 *)(p + 0x54) = pixels & 0x0FFFFFFF;
            *(unsigned long *)(p + 0x58) = 0;
            pixels += 0x400;
            p += 0x60;
        }
    }
    off = buffer_index << 2;
    *(u32 *)(p + 0x00) = 0x20000000;
    q = (u32 *)((u8 *)movie_frame_upload_packets + off);
    *(u32 *)(p + 0x04) = *q;
    *(u32 *)(p + 0x08) = 0;
    *(u32 *)(p + 0x0C) = 0;
    dma_build_setup_chain((*q & 0x0FFFFFFF) | 0x20000000, 1);
}
