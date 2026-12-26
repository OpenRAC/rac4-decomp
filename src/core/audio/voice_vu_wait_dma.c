/* cflags: -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

/* Waits until earlier stores have reached memory, then empties the pipeline. */
static __inline__ void finish_stores(void) {
    CpuSync();
    CpuSyncP();
}

/* Waits until the DMA channel that writes to VU0's data memory has stopped. */
void voice_vu_wait_dma(void) {
    finish_stores();
    while (*(volatile s32 *)0x10008000 & 0x100) {
    }
}
