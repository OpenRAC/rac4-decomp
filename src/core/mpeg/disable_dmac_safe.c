/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 disable_dmac(s32);

/* Stops the interrupts of a DMA channel through system call 23, with interrupts off meanwhile if they were on. */
s32 disable_dmac_safe(s32 channel) {
    s32 result;
    u32 enabled = CpuGetStatus();

    enabled &= 0x10000;
    if (enabled) {
        disable_interrupts();
    }
    result = disable_dmac(channel);
    CpuSync();
    if (enabled) {
        enable_interrupts();
    }
    return result;
}
