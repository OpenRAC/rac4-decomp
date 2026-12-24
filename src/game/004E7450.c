#include "common.h"

extern void func_004535E0(s32);
void *D_002206EC = 0;

/* Sends a DMA source chain on the VIF0 channel, unless it was the last one sent: waits for the channel, starts the transfer and waits for it to finish. */
void func_004E7450(const void *packet)
{
    if (packet != D_002206EC) {
        while (*(volatile u32 *)0x10008000 & 0x100) {
            func_004535E0(0x10);
        }
        *(volatile u32 *)0x10008020 = 0;
        *(volatile u32 *)0x10008030 = (u32)packet & 0xFFFFFFF;
        *(volatile u32 *)0x10008000 = 0x145;
        D_002206EC = (void *)packet;
        while (*(volatile u32 *)0x10008000 & 0x100) {
            func_004535E0(0x10);
        }
    }
}
