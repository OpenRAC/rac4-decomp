/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

/* Drops, without writing them back, the data cache lines that hold an address from start to end: looks at the tag of each of the 64 lines in both ways. */
void dcache_invalidate_lines(u32 start, u32 end) {
    s32 line;
    u32 address;

    for (line = 0; line < 0x1000; line += 0x40) {
        CpuSync();
        CpuCache(0x10, 0, line);
        CpuSync();
        address = (CpuGetTagLo() & 0xFFFFF000) + line;
        if (address >= start && address <= end) {
            CpuSync();
            CpuCache(0x16, 0, line);
            CpuSync();
        }
        CpuSync();
        CpuCache(0x10, 1, line);
        CpuSync();
        address = (CpuGetTagLo() & 0xFFFFF000) + line;
        if (address >= start && address <= end) {
            CpuSync();
            CpuCache(0x16, 1, line);
            CpuSync();
        }
        CpuSync();
    }
}
