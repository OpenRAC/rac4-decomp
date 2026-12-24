/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

/* Are interrupts off? Returns 1 if the enable bit of Status is clear. */
s32 func_001275F0(void) {
    return (CpuGetStatus() ^ 1) & 1;
}
