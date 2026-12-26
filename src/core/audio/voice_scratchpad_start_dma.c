/* cflags: -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

/* Starts a DMA transfer of size bytes from source to the scratchpad address target once the channel is free. */
void voice_scratchpad_start_dma(s32 source, s32 target, s32 size) {
    CpuSync();
    CpuSyncP();
    while (*(volatile s32 *)0x1000D400 & 0x100) {
    }
    *(volatile s32 *)0x1000D410 = source;
    *(volatile s32 *)0x1000D480 = target;
    *(volatile s32 *)0x1000D420 = size >> 4;
    *(volatile s32 *)0x1000D400 = 0x101;
}
