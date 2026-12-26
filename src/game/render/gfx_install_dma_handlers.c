/* C adapted from rac3-decomp func_003A9DF8 (NTSC-U func_003A9CB0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gfx_vif1_dma_handler_id;
extern s32 D_00221E4C;
extern s32 vif1_dma_interrupt_handler(s32);
extern s32 dma_interrupt_trap_handler(s32);
extern s32 add_dmac_handler(s32, s32 (*)(s32), s32);
extern s32 enable_dmac_safe(s32);
/* Installs the DMA channel 1 interrupt handler and the handler for interrupt 15, once, and
   enables the channel's interrupt. */
void gfx_install_dma_handlers(void) {
    if (gfx_vif1_dma_handler_id == 0 && D_00221E4C == 0) {
        volatile u32 *dma_status = (volatile u32 *)0x1000E010;
        if ((*dma_status & 0x20000) == 0) {
            *(u32 *)0x1000E010 = 0x20000;
        }
        gfx_vif1_dma_handler_id = add_dmac_handler(1, vif1_dma_interrupt_handler, 0);
        D_00221E4C = add_dmac_handler(0xF, dma_interrupt_trap_handler, 0);
        enable_dmac_safe(1);
    }
}
