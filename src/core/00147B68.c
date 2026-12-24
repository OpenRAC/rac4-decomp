/* cflags: -G0 */
#include "common.h"
#include "cpu.h"

/* Waits until earlier stores have reached memory, then empties the pipeline. */
static __inline__ void finish_stores(void) {
    CpuSync();
    CpuSyncP();
}

/* Waits until the DMA channel that writes to the scratchpad has stopped. */
void func_00147B68(void) {
    finish_stores();
    while (*(volatile s32 *)0x1000D400 & 0x100) {
    }
}
