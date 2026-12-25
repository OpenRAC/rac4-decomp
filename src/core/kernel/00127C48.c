/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern void func_00126BD0(s32);

/* Interrupt handler: runs the system call on the value it was installed with. */
s32 func_00127C48(s32 cause, s32 unused1, s32 unused2, s32 value) {
    func_00126BD0(value);
    CpuSync();
    CpuEnableInt();
    return 0;
}
