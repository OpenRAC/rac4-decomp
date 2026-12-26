#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern unsigned int *dma_packet_ptr;
extern unsigned char D_004CAF70[];

/* Append four words to the command stream. */
void gs_alpha_blend_state_add_mp_menu(void) {
    dma_packet_ptr[0] = 0x30000004;
    dma_packet_ptr[1] = (unsigned int)D_004CAF70;
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = 0x50000004;
    dma_packet_ptr += 4;
}
