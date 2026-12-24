/* cflags: -G0 */
#include "common.h"
#include "cpu.h"

/* Waits until earlier stores have reached memory, then empties the pipeline. */
static __inline__ void finish_stores(void) {
    CpuSync();
    CpuSyncP();
}

/* Starts a DMA transfer of size bytes from source to the scratchpad address target once the channel is free. */
void func_00147B00(s32 source, s32 target, s32 size) {
    finish_stores();
    while (*(volatile s32 *)0x1000D400 & 0x100) {
    }
    *(volatile s32 *)0x1000D410 = source;
    *(volatile s32 *)0x1000D480 = target;
    *(volatile s32 *)0x1000D420 = size >> 4;
    *(volatile s32 *)0x1000D400 = 0x101;
}
