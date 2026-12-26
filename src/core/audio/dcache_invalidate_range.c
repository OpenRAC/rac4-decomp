/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

extern void disable_interrupts(void);
extern void enable_interrupts(void);
extern void dcache_invalidate_lines(u32, u32);

/* Run the range operation on the two addresses, rounded down to 64 bytes, with interrupts off. */
void dcache_invalidate_range(u32 start, u32 end) {
    u32 on = CpuGetStatus();

    on &= 0x10000;

    if (on != 0) {
        disable_interrupts();
    }
    dcache_invalidate_lines(start & ~0x3F, end & ~0x3F);
    if (on != 0) {
        enable_interrupts();
    }
}
