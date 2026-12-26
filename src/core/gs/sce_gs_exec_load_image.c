/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012CCC8 (NTSC-U func_0012CCC8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern int kprintf();
extern char gs_load_image_error_text[];

/* Sends a prepared image upload to the GS over DMA channel 2 (GIF): the header packet and then
   the image data. Returns 0, or -1 on DMA timeout. */
int sceGsExecLoadImage(u64 *packet, u64 *image)
{
    u32 spins;

    spins = 0;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (spins++ > 0x1000000) {
            goto L1;
        }
    }
    *(volatile u32 *)0x1000A020 = 6;
    if (((u32)packet & 0x70000000) == 0x70000000) {
        *(volatile u32 *)0x1000A010 = ((u32)packet & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile u32 *)0x1000A010 = (u32)packet & 0x0FFFFFFF;
    }
    *(volatile u32 *)0x1000A000 = 0x101;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (spins++ > 0x1000000) {
            goto L1;
        }
    }
    *(volatile u32 *)0x1000A020 = packet[10] & 0x7FFF;
    if (((u32)image & 0x70000000) != 0x70000000) {
        goto L2;
    }
    *(volatile u32 *)0x1000A010 = ((u32)image & 0x0FFFFFFF) | 0x80000000;
    goto L3;
L1:
    kprintf(gs_load_image_error_text);
    return -1;
L2:
    *(volatile u32 *)0x1000A010 = (u32)image & 0x0FFFFFFF;
L3:
    *(volatile u32 *)0x1000A000 = 0x101;
    return 0;
}
