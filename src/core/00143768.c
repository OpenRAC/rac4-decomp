/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

typedef struct {
    volatile s32 f0; /* volatile: this interrupt handler */
    s32 f4;
    s32 f8;
    u32 fC;
    s32 f10;
} Type1;

/* Interrupt handler of the DMA channel that feeds the picture decoder: starts the transfer of the next kilobyte, the shorter last piece, or notes that all is sent. */
s32 func_00143768(s32 channel, Type1 *state) {
    s32 last;

    *(volatile u32 *)0x1000E010 = 8;
    state->f0++;
    if (*(volatile u32 *)0x1000B020 != 0 || (*(volatile u32 *)0x1000B000 & 0x100)) {
        state->f4 = 1;
        CpuSync();
        CpuEnableInt();
        return 0;
    }
    last = state->f10 - 1;
    if (state->f0 < last) {
        *(volatile u32 *)0x1000B010 = state->fC;
        *(volatile u32 *)0x1000B020 = 0xFFC0;
        *(volatile u32 *)0x1000B000 = 0x100;
        *(volatile u32 *)0x10002000 = 0x700003FF;
        state->fC = (state->fC + 0xFFC00) & 0xFFFFFFF;
    } else if (state->f0 == last) {
        state->f8 -= state->f0 * 0x3FF;
        *(volatile u32 *)0x1000B010 = state->fC;
        *(volatile u32 *)0x1000B020 = state->f8 << 6;
        *(volatile u32 *)0x1000B000 = 0x100;
        *(volatile u32 *)0x10002000 = state->f8 | 0x70000000;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
