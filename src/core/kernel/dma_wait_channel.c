/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac2-decomp func_00126E60 (commit 1243c8ea) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void D_001294F0();
extern void D_001294F0(void *);
extern int dma_stop_channel(void *);
extern char str_libdma_sync_timeout[];
extern void dma_wait_channel(void *);
/* Waits until the DMA channel is idle; after about 16 million polls it prints a message and
   pauses the channel. */
void dma_wait_channel(void *channel) {
    int spins = 0x1000000;

    while ((*(volatile int *)channel & 0x100) != 0) {
        if (--spins < 0) {
            D_001294F0(str_libdma_sync_timeout);
            dma_stop_channel(channel);
        }
    }
}
