/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac2-decomp func_00126F60 (commit 1243c8ea) */
#include "common.h"
#include "names/core.h"

extern void dma_memclr(char *, int);
extern int D_00167BC0[];
extern int D_00194E48[];
extern int func_00139BC0(void *);
/* Resets the DMA controller: clears the channel registers and status, installs a zeroed
   environment and, if asked, enables DMA. Returns the previous enable bit. */
int sceDmaReset(int enable) {
    char env[0x14];
    int was_enabled;
    int i;

    was_enabled = *(volatile unsigned int *)0x1000E000 & 1;

    for (i = 0; i < 10; i++) {
        if (D_00194E48[i] != 0) {
            int *channel_regs = (int *)D_00167BC0[i];
            channel_regs[0] = 0;
            channel_regs[0xC] = 0;
            channel_regs[4] = 0;
            channel_regs[0x14] = 0;
            channel_regs[0x10] = 0;
            channel_regs[0x20] = 0;
        }
    }

    *(unsigned int *)0x1000E010 = 0xFF1F;
    *(unsigned int *)0x1000E010 = *(volatile unsigned int *)0x1000E010 & 0xFF1F0000;

    dma_memclr(env, 0x14);
    func_00139BC0(env);

    if (enable == 1) {
        *(volatile unsigned int *)0x1000E000 = *(volatile unsigned int *)0x1000E000 | 1;
    }
    return was_enabled;
}
