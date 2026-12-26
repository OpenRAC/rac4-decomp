/* cflags: -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

/* Starts the DMA channel to VU0 on the chain at the address chain once the channel is free. */
void voice_vu_start_chain_dma(s32 chain) {
    CpuSync();
    CpuSyncP();
    while (*(volatile s32 *)0x10008000 & 0x100) {
    }
    *(volatile s32 *)0x10008020 = 0;
    *(volatile s32 *)0x10008030 = chain & 0x0FFFFFFF;
    *(volatile s32 *)0x10008000 = 0x145;
}
