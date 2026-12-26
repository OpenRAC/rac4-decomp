/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
extern s32 sif_set_dma(void *, s32);

typedef struct {
    void *source;
    u32 destination;
    s32 size;
    s32 fC;
} DmaTransfer;

/* Releases one record; when the last outstanding one is released, sends the read position to the
   other processor by DMA. The two span arguments are unused. Returns 0. */
s32 net_ring_release(u8 *ring, u8 *first, u8 *second) {
    DmaTransfer transfer;
    s32 sz;
    if (--*(s32 *)(ring + 4) == 0) {
        sz = 0x10;
        *(s32 *)*(u32 **)(ring + 0x30) = *(s32 *)(ring + 0x1C) - *(s32 *)(ring + 0x28);
        libc_memset(&transfer, 0, 0x10);
        transfer.source = *(void **)(ring + 0x30);
        transfer.size = sz;
        transfer.destination = *(u32 *)(ring + 0x40);
        sif_set_dma(&transfer, 1);
    }
    return 0;
}
