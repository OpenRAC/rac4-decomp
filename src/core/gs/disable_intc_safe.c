/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 disable_intc(s32);

/* Calls the kernel service with interrupts off and turns them on again if they were on. */
s32 disable_intc_safe(s32 arg) {
    s32 enabled = CpuGetStatus();
    s32 result;

    enabled &= 0x10000;
    if (enabled) {
        disable_interrupts();
    }
    result = disable_intc(arg);
    CpuSync();
    if (enabled) {
        enable_interrupts();
    }
    return result;
}
