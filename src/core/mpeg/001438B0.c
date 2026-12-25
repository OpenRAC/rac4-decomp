/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

typedef struct {
    u32 left;
    u32 from;
} Type1;

/* The interrupt handler of the IPU's input DMA: sends the next part of the ring buffer, at most 0xFFFF quadwords; 1 when nothing is left. */
s32 func_001438B0(s32 channel, Type1 *input) {
    *(volatile u32 *)0x1000E010 = 0x10;
    if (input->left == 0) {
        CpuSync();
        CpuEnableInt();
        return 1;
    }
    if (input->left > 0xFFFF) {
        *(volatile u32 *)0x1000B410 = input->from;
        *(volatile u32 *)0x1000B420 = 0xFFFF;
        *(volatile u32 *)0x1000B400 = 0x101;
        input->from = (input->from + 0xFFFF0) & 0xFFFFFFF;
        input->left -= 0xFFFF;
    } else {
        *(volatile u32 *)0x1000B410 = input->from;
        *(volatile u32 *)0x1000B420 = input->left;
        *(volatile u32 *)0x1000B400 = 0x101;
        input->left = 0;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
