/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00133BB8 (NTSC-U func_00133BB8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* libmpeg/libipu: IPU command word from the sync value; 2.9-ee-991111 */
extern s32 disable_interrupts(void);
extern void enable_interrupts(void);
/* Starts the DMA from the IPU output FIFO into a buffer of `b` bytes, translating a scratchpad
   address into the DMA form. Interrupts are disabled while the registers are written. */
void mpeg_start_ipu_output_dma(s32 address, s32 size) {
    u32 x;
    s32 interrupts_were_on;

    x = address;
    interrupts_were_on = disable_interrupts();
    if ((x >> 28) == 7) {
        x &= 0xFFFFFFF;
        x |= 0x80000000;
    } else {
        x &= 0xFFFFFFF;
    }
    *(volatile u32 *)0x1000B010 = x;
    *(volatile s32 *)0x1000B020 = size >> 4;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (interrupts_were_on) {
        enable_interrupts();
    }
}
