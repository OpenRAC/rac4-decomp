#include "common.h"
#include "names/level_00.h"
extern unsigned int *dma_packet_ptr;
extern char D_004CAF40[];

/* Append four words to the current command buffer. */
void func_L00_00679468(void) {
    dma_packet_ptr[0] = 0x30000003;
    dma_packet_ptr[1] = (unsigned int) D_004CAF40;
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = 0x50000003;
    dma_packet_ptr += 4;
}
