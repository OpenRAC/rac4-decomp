#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void spin_wait(s32);
void *vif0_last_chain = 0;

/* Sends a DMA source chain on the VIF0 channel, unless it was the last one sent: waits for the channel, starts the transfer and waits for it to finish. */
void vif0_send_chain_once(const void *packet)
{
    if (packet != vif0_last_chain) {
        while (*(volatile u32 *)0x10008000 & 0x100) {
            spin_wait(0x10);
        }
        *(volatile u32 *)0x10008020 = 0;
        *(volatile u32 *)0x10008030 = (u32)packet & 0xFFFFFFF;
        *(volatile u32 *)0x10008000 = 0x145;
        vif0_last_chain = (void *)packet;
        while (*(volatile u32 *)0x10008000 & 0x100) {
            spin_wait(0x10);
        }
    }
}
