/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00139F90 (NTSC-U func_00139F90, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

/* Stops both IPU DMA channels with interrupts off and DMA suspended, clears their transfer
   counts and resets the IPU. */
void mpeg_abort_ipu_dma(void) {
    s32 was_enabled;
    volatile s32 *d_enabler;
    volatile s32 *d_enablew;

    was_enabled = disable_interrupts();
    d_enabler = (volatile s32 *)0x1000F520;
    d_enablew = (volatile s32 *)0x1000F590;
    *d_enablew = *d_enabler | 0x10000;
    *(volatile s32 *)0x1000B000 = 0;
    *(volatile s32 *)0x1000B400 = 0;
    *d_enablew = *d_enabler & 0xFFFEFFFF;
    if (was_enabled != 0) {
        enable_interrupts();
    }
    *(volatile s32 *)0x1000B020 = 0;
    *(volatile s32 *)0x1000B420 = 0;
    *(volatile s32 *)0x10002010 = 0x40000000;
}
