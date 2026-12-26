/* cflags: @ee29-01 -O2 -G2 -fno-builtin -Wa,-G0 */
#include "common.h"
#include "names/core.h"


/* Waits until both vector units, their interfaces and the graphics path are idle. */
s32 graphics_wait_paths_idle(void) {
    s32 busy;
    do {
        u32 vpu_status;
        busy = 0;
        if (*(volatile u32 *)0x10009000 & 0x100) {
            busy = 1;
        }
        if (*(volatile u32 *)0x1000A000 & 0x100) {
            busy |= 2;
        }
        if (*(volatile u32 *)0x10003C00 & 3) {
            busy |= 4;
        }
        __asm__ __volatile__(".set push\n\t.set noreorder\n\tcfc2.ni %0, $vi29\n\t.set pop" : "=r"(vpu_status));
        if (vpu_status & 0x100) {
            busy |= 8;
        }
        if (*(volatile u32 *)0x10003020 & 0xC00) {
            busy |= 0x10;
        }
    } while (busy != 0);
    return 0;
}
