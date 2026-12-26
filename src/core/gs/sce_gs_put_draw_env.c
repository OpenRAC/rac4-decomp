/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern char gs_put_draw_env_error_text[];
extern s32 kprintf();

/* Sends a GIF packet over DMA channel 2; returns 0, or -1 if the channel stays busy. */
s32 sce_gs_put_draw_env(u64 *tag)
{
    u32 spins = 0;

    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (spins++ > 0x1000000) {
            kprintf(gs_put_draw_env_error_text);
            return -1;
        }
    }
    *(volatile u32 *)0x1000A020 = (s32)(*tag & 0x7FFF) + 1;
    if (((u32)tag & 0x70000000) == 0x70000000) {
        *(volatile u32 *)0x1000A010 = ((u32)tag & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile u32 *)0x1000A010 = (u32)tag & 0x0FFFFFFF;
    }
    *(volatile u32 *)0x1000A000 = 0x101;
    return 0;
}
