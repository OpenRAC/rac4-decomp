/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern s32 func_001268F0(s32);

/* Calls the kernel service with interrupts off and turns them on again if they were on. */
s32 func_00127600(s32 arg) {
    s32 enabled = CpuGetStatus();
    s32 result;

    enabled &= 0x10000;
    if (enabled) {
        func_0012D420();
    }
    result = func_001268F0(arg);
    CpuSync();
    if (enabled) {
        func_0012D470();
    }
    return result;
}
