/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

/* Turns interrupts on. Returns 1 if they were on already. */
s32 func_0012D470(void) {
    u32 on = CpuGetStatus() & 0x10000;

    CpuEnableInt();
    return on != 0;
}
