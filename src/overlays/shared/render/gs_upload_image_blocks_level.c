#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_004C6030 (src/levels/shared/L01_004C5F70.c, GPL-3.0), the same code in both games. */

extern u32 *dma_packet_ptr;
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
/* Uploads a buffer to GS memory in 64 by 64 blocks, rounding the size up to 0x4000: each block
   adds an image transfer setup and a reference to 0x3000 bytes of source to the DMA list. */
void gs_upload_image_blocks_level(s32 source, s32 gs_address, s32 size) {
    s32 remaining;
    s32 gs_offset = 0;
    s32 source_offset = 0;
    remaining = (size + 0x3FFF) & ~0x3FFF;
    while (remaining > 0) {
        dma_packet_ptr[0] = 0x10000006;
        dma_packet_ptr[1] = 0;
        dma_packet_ptr[2] = 0;
        dma_packet_ptr[3] = 0x50000006;
        dma_packet_ptr += 4;
        sce_gs_set_def_load_image(dma_packet_ptr, (gs_address + gs_offset) >> 8, 1, 1, 0, 0, 64, 64);
        gs_offset += 0x4000;
        remaining -= 0x4000;
        dma_packet_ptr = (u32 *)((u8 *)dma_packet_ptr + 0x60);
        dma_packet_ptr[0] = 0x30000300;
        dma_packet_ptr[1] = source + source_offset;
        dma_packet_ptr[2] = 0;
        dma_packet_ptr[3] = 0x50000300;
        dma_packet_ptr += 4;
        source_offset += 0x3000;
    }
}
