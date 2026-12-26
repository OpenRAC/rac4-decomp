/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B2360 (NTSC-U func_003B21C0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void dma_ipu_to_set_chcr(s32);
extern void delete_sema(s32);
/* Stops the DMA channel to the IPU, clears its registers, deletes the ring's semaphore and
   returns 1. */
s32 vi_buf_delete(u8 *vi_buf) {
    dma_ipu_to_set_chcr(5);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = 0;
    *(volatile u32 *)0x1000B430 = 0;
    delete_sema(*(s32 *)(vi_buf + 0x40));
    return 1;
}
