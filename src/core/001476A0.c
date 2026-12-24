/* cflags: -G0 */
#include "common.h"
#include "cpu.h"

/* Waits until earlier stores have reached memory, then empties the pipeline. */
static __inline__ void finish_stores(void) {
    CpuSync();
    CpuSyncP();
}

/* Starts the DMA channel to VU0 on the chain at the address chain once the channel is free. */
void func_001476A0(s32 chain) {
    finish_stores();
    while (*(volatile s32 *)0x10008000 & 0x100) {
    }
    *(volatile s32 *)0x10008020 = 0;
    *(volatile s32 *)0x10008030 = chain & 0x0FFFFFFF;
    *(volatile s32 *)0x10008000 = 0x145;
}
