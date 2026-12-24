/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern s32 func_00126900(s32);

/* Calls func_00126900 with interrupts off, and turns them on again if they were. */
s32 func_00127738(s32 arg) {
    s32 result;
    u32 enabled = CpuGetStatus();

    enabled &= 0x10000;
    if (enabled) {
        func_0012D420();
    }
    result = func_00126900(arg);
    CpuSync();
    if (enabled) {
        func_0012D470();
    }
    return result;
}
