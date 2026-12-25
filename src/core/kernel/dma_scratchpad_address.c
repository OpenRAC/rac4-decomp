#include "common.h"
#include "names/core.h"

/* Converts a scratchpad address (0x7xxxxxxx) into the form DMA expects, with the top bit set;
   other addresses are unchanged. */
u32 dma_scratchpad_address(u32 address) {
    if (address >> 28 == 7) {
        address = address & 0xFFFFFFF;
        address = address | 0x80000000;
    }
    return address;
}
