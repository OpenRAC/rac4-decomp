/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A280 (NTSC-U func_0013A280, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern void set_ipu_to_dma_chcr(s32);
extern void set_ipu_from_dma_chcr(s32);

/* Stops both IPU DMA channels and saves their registers and the IPU control state into the nine
   words at p, waiting for the output FIFO to drain. */
void sce_ipu_stop_dma(u8 *state)
{
    u32 *words = (u32 *)state;

    set_ipu_to_dma_chcr(1);
    words[0] = *(volatile u32 *)0x1000B410;
    words[1] = *(volatile u32 *)0x1000B430;
    words[2] = *(volatile u32 *)0x1000B420;
    words[3] = *(volatile u32 *)0x1000B400;
    while (*(volatile u32 *)0x10002010 & 0xF0) {
    }
    set_ipu_from_dma_chcr(0);
    words[4] = *(volatile u32 *)0x1000B010;
    words[5] = *(volatile u32 *)0x1000B020;
    words[6] = *(volatile u32 *)0x1000B000;
    words[7] = *(volatile u32 *)0x10002020;
    words[8] = *(volatile u32 *)0x10002010;
}
