/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

/* Waits for the start of the next vertical blank. */
void wait_vblank_start(void)
{
    s32 on;

    on = disable_interrupts();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (on) {
        enable_interrupts();
    }
    while (!(*(volatile u32 *)0x1000F000 & 4)) {
    }
    on = disable_interrupts();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (on) {
        enable_interrupts();
    }
}
