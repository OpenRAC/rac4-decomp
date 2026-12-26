/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

extern void interrupt_signal_sema(s32);

/* Interrupt handler: runs the system call on the value it was installed with. */
s32 alarm_signal_sema_handler(s32 cause, s32 unused1, s32 unused2, s32 value) {
    interrupt_signal_sema(value);
    CpuSync();
    CpuEnableInt();
    return 0;
}
