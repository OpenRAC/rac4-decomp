/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern s32 func_00126910(s32);

/* Stops the interrupts of a DMA channel through system call 23, with interrupts off meanwhile if they were on. */
s32 func_001276D0(s32 channel) {
    s32 result;
    u32 enabled = CpuGetStatus();

    enabled &= 0x10000;
    if (enabled) {
        func_0012D420();
    }
    result = func_00126910(channel);
    CpuSync();
    if (enabled) {
        func_0012D470();
    }
    return result;
}
