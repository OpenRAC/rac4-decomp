/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 wait_sema(s32);
extern s32 signal_sema(s32);
extern void dma_ipu_to_set_chcr(s32);
extern void dma_ipu_from_set_chcr(s32);

/* Stop the IPU input and output DMA channels and save their registers and the IPU state. */
s32 vi_buf_stop_dma(s32 *ring)
{
    wait_sema(ring[0x10]);
    ring[0x11] = 0;
    dma_ipu_to_set_chcr(5);
    ring[7] = *(volatile s32 *)0x1000B410;
    ring[8] = *(volatile s32 *)0x1000B430;
    ring[9] = *(volatile s32 *)0x1000B420;
    ring[10] = *(volatile s32 *)0x1000B400;
    if (*(volatile s32 *)0x10002010 & 0xF0) {
        do {
        } while (*(volatile s32 *)0x10002010 & 0xF0);
    }
    dma_ipu_from_set_chcr(0);
    ring[11] = *(volatile s32 *)0x1000B010;
    ring[12] = *(volatile s32 *)0x1000B020;
    ring[13] = *(volatile s32 *)0x1000B000;
    ring[14] = *(volatile s32 *)0x10002020;
    ring[15] = *(volatile s32 *)0x10002010;
    signal_sema(ring[0x10]);
    return 1;
}
