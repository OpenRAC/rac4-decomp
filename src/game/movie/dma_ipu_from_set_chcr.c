/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B1930 (NTSC-U func_003B1790, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void disable_interrupts(void);
extern void enable_interrupts(void);
/* Starts the DMA channel from the IPU with the given channel control value, holding all DMA
   while it writes the register. */
void dma_ipu_from_set_chcr(s32 chcr) {
    disable_interrupts();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    enable_interrupts();
}
