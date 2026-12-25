#include "common.h"
#include "names/level_00.h"
extern unsigned int *dma_packet_ptr;
extern char D_0020BCB0[];

/* Writes four command words and advances the output pointer. */
void func_L00_005C50F8(void) {
    dma_packet_ptr[0] = 0x30000026;
    dma_packet_ptr[1] = (unsigned int)D_0020BCB0;
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = 0x50000026;
    dma_packet_ptr += 4;
}
