#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 shrub_textures_upload_chain(s32);
extern void func_L00_00679408(void);
extern s32 *frame_link_packet;
extern s32 shrub_textures_peak_upload_size;
extern s32 *dma_packet_ptr;
extern s32 vram_alloc_ptr;

/* Closes off the DMA chain of this frame with link tags around the packets built by
   `shrub_textures_upload_chain`, and keeps the largest size that returns in `shrub_textures_peak_upload_size`. */
void shrub_textures_link_upload_chain(void) {
    s32 *link;
    s32 size;

    link = dma_packet_ptr;
    dma_packet_ptr = link + 4;
    frame_link_packet[0] = 0x20000000;
    frame_link_packet[1] = (s32)dma_packet_ptr;
    frame_link_packet[2] = 0;
    frame_link_packet[3] = 0;
    size = shrub_textures_upload_chain(vram_alloc_ptr);
    func_L00_00679408();
    if (shrub_textures_peak_upload_size < size) {
        shrub_textures_peak_upload_size = size;
    }
    dma_packet_ptr[0] = 0x20000000;
    dma_packet_ptr[1] = (s32)(frame_link_packet + 4);
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = 0;
    dma_packet_ptr += 4;
    link[0] = 0x20000000;
    link[1] = (s32)dma_packet_ptr;
    link[2] = 0;
    link[3] = 0;
}
