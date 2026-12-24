/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern void func_00126F10(volatile s32 *flag, volatile long *out); /* volatile: the vertical blank handler */

/* wait_vblank_flag: Register a kernel flag and wait for it or the vertical blank interrupt.
 * Acknowledge the interrupt and return the kernel's saved result. */
long func_001270C0(void)
{
    volatile s32 signalled; /* volatile: the vertical blank handler */
    volatile long result; /* volatile: the vertical blank handler */
    s32 restoreInterrupts;

    signalled = 0;
    func_00126F10(&signalled, &result);
    restoreInterrupts = func_0012D420();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (restoreInterrupts) {
        func_0012D470();
    }
    while ((*(volatile u32 *)0x1000F000 & 4) == 0) {
        if (signalled != 0) {
            break;
        }
    }
    restoreInterrupts = func_0012D420();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (restoreInterrupts) {
        func_0012D470();
    }
    return result;
}
