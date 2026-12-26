/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

/* Are interrupts off? Returns 1 if the enable bit of Status is clear. */
s32 interrupts_are_disabled(void) {
    return (CpuGetStatus() ^ 1) & 1;
}
