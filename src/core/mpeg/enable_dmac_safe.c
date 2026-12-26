/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 enable_dmac(s32);

/* Calls `enable_dmac` with interrupts off, and turns them on again if they were. */
s32 enable_dmac_safe(s32 arg) {
    s32 result;
    u32 enabled = CpuGetStatus();

    enabled &= 0x10000;
    if (enabled) {
        disable_interrupts();
    }
    result = enable_dmac(arg);
    CpuSync();
    if (enabled) {
        enable_interrupts();
    }
    return result;
}
