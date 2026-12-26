#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    s32 source;
    s32 destination;
    s32 size;
    s32 fC;
} SifDmaRequest;

extern void sif_set_dma(SifDmaRequest *, s32);

/* Sends a block to the IOP by SIF DMA in pieces of at most 0xFFFF0 bytes. */
void sif_dma_send_chunked(s32 source, s32 dest, s32 size)
{
    s32 remaining = size;
    s32 offset = 0;
    s32 maximum = 0xFFFF0;
    s32 chunk;
    SifDmaRequest params;
    do {
        chunk = maximum < remaining ? maximum : remaining;
        params.source = source + offset;
        params.destination = dest + offset;
        params.size = chunk;
        params.fC = 0;
        sif_set_dma(&params, 1);
        remaining -= chunk;
        offset += chunk;
    } while (remaining != 0);
}
