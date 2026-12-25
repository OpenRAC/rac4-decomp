/* C adapted from rac3-decomp func_003A9DF8 (NTSC-U func_003A9CB0, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern s32 D_00221E48;
extern s32 D_00221E4C;
extern s32 func_004E8168(s32);
extern s32 func_004E8268(s32);
extern s32 func_001268B0(s32, s32 (*)(s32), s32);
extern s32 func_00127738(s32);
/* Installs the DMA channel 1 interrupt handler and the handler for interrupt 15, once, and
   enables the channel's interrupt. */
void gfx_install_dma_handlers(void) {
    if (D_00221E48 == 0 && D_00221E4C == 0) {
        volatile u32 *dma_status = (volatile u32 *)0x1000E010;
        if ((*dma_status & 0x20000) == 0) {
            *(u32 *)0x1000E010 = 0x20000;
        }
        D_00221E48 = func_001268B0(1, func_004E8168, 0);
        D_00221E4C = func_001268B0(0xF, func_004E8268, 0);
        func_00127738(1);
    }
}
