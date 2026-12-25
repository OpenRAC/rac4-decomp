/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "cpu.h"

/* Reads the cycle counter. */
u32 func_01EABAE8(void) {
    u32 cycles;

    cycles = CpuGetCount();
    CpuSyncP();
    return cycles;
}
