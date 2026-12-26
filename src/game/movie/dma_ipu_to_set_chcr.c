#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 disable_interrupts();
extern s32 enable_interrupts();

// Set bit 0x10000 in the register at 0x1000F590, store arg0 at 0x1000B400, then clear the bit again.
void dma_ipu_to_set_chcr(s32 arg0) {
    disable_interrupts();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B400 = arg0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    enable_interrupts();
}
