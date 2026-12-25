#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

extern s32 func_L00_006688C8(s32);
extern void func_L00_00679408(void);
extern s32 *D_00222D68;
extern s32 D_00222D70;
extern s32 *dma_packet_ptr;
extern s32 vram_alloc_ptr;

/* Closes off the DMA chain of this frame with link tags around the packets built by
   func_L00_006688C8, and keeps the largest size that returns in D_00222D70. */
void func_L00_00666CE8(void) {
    s32 *link;
    s32 size;

    link = dma_packet_ptr;
    dma_packet_ptr = link + 4;
    D_00222D68[0] = 0x20000000;
    D_00222D68[1] = (s32)dma_packet_ptr;
    D_00222D68[2] = 0;
    D_00222D68[3] = 0;
    size = func_L00_006688C8(vram_alloc_ptr);
    func_L00_00679408();
    if (D_00222D70 < size) {
        D_00222D70 = size;
    }
    dma_packet_ptr[0] = 0x20000000;
    dma_packet_ptr[1] = (s32)(D_00222D68 + 4);
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = 0;
    dma_packet_ptr += 4;
    link[0] = 0x20000000;
    link[1] = (s32)dma_packet_ptr;
    link[2] = 0;
    link[3] = 0;
}
