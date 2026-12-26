#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 flush_cache(s32);                              /* extern */
s32 sif_set_dma(void *, s32);                      /* extern */

/* Sends a block to the IOP over SIF DMA, retrying until it is queued, and returns the size; does
   nothing for a size of 0 or less. */
s32 iop_dma_send(s32 arg0, s32 dest, s32 source, s32 size) {
    s32 transfer[4];

    if (size <= 0) {
        return 0;
    }

    flush_cache(0);
    transfer[0] = source;
    transfer[1] = dest;
    transfer[2] = size;
    transfer[3] = 0;

    while (sif_set_dma(transfer, 1) == 0) {
        ;
    }

    return size;
}
