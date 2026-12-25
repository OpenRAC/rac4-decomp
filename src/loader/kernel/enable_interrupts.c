/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/loader.h"

/* Turns interrupts on. Returns 1 if they were on already. */
s32 loader_enable_interrupts(void) {
    u32 on = CpuGetStatus() & 0x10000;

    CpuEnableInt();
    return on != 0;
}
