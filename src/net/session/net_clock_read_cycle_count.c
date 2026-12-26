/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/net.h"

/* Reads the cycle counter. */
u32 net_clock_read_cycle_count(void) {
    u32 cycles;

    cycles = CpuGetCount();
    CpuSyncP();
    return cycles;
}
