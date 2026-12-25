/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A190 (NTSC-U func_0013A190, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts();
extern s32 enable_interrupts();
/* Writes chcr to the CHCR of the to-IPU DMA channel while DMA is suspended and interrupts are
   off; a second copy used by sce_ipu_init. */
void ipu_init_set_to_dma_chcr(s32 chcr) {
    s32 was_enabled;
    was_enabled = disable_interrupts();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B400 = chcr;
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (was_enabled != 0) {
        enable_interrupts();
    }
}
