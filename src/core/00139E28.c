/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern int func_0012D420();

/* dma_stop_channel: Suspend DMA updates while clearing the channel start bit in control.
 * Restore the prior enable and interrupt state and return the old control word. */
u32 func_00139E28(volatile u32 *control) /* volatile: the control register of a DMA channel, which the DMA controller clears */
{
    u32 previous;
    u32 enable;
    s32 restoreInterrupts;

    restoreInterrupts = func_0012D420();
    enable = *(volatile u32 *)0x1000F520;
    if (!(enable & 0x10000)) {
        *(volatile u32 *)0x1000F590 = enable | 0x10000;
    }
    *(volatile u32 *)0x1000E000;
    previous = *control;
    *control = previous & 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = enable;
    if (restoreInterrupts) {
        func_0012D470();
    }
    return previous;
}
