/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct {
    volatile s32 chunks_done; /* volatile: this interrupt handler */
    s32 finished;
    s32 macroblock_count;
    u32 destination;
    s32 chunk_count;
} IpuOutputDma;

/* Interrupt handler of the DMA channel that feeds the picture decoder: starts the transfer of the next kilobyte, the shorter last piece, or notes that all is sent. */
s32 mpeg_convert_dma_handler(s32 channel, IpuOutputDma *state) {
    s32 last;

    *(volatile u32 *)0x1000E010 = 8;
    state->chunks_done++;
    if (*(volatile u32 *)0x1000B020 != 0 || (*(volatile u32 *)0x1000B000 & 0x100)) {
        state->finished = 1;
        CpuSync();
        CpuEnableInt();
        return 0;
    }
    last = state->chunk_count - 1;
    if (state->chunks_done < last) {
        *(volatile u32 *)0x1000B010 = state->destination;
        *(volatile u32 *)0x1000B020 = 0xFFC0;
        *(volatile u32 *)0x1000B000 = 0x100;
        *(volatile u32 *)0x10002000 = 0x700003FF;
        state->destination = (state->destination + 0xFFC00) & 0xFFFFFFF;
    } else if (state->chunks_done == last) {
        state->macroblock_count -= state->chunks_done * 0x3FF;
        *(volatile u32 *)0x1000B010 = state->destination;
        *(volatile u32 *)0x1000B020 = state->macroblock_count << 6;
        *(volatile u32 *)0x1000B000 = 0x100;
        *(volatile u32 *)0x10002000 = state->macroblock_count | 0x70000000;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
