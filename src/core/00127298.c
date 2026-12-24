/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern u8 *D_0016468C;
extern u8 *func_00126B80(void);
extern s32 *func_0011A1A0(void);

/* Moves the end of the heap up by the request, or sets ENOMEM and returns -1. */
void *func_00127298(s32 incr)
{
    u32 enabled;
    u8 *next;
    u8 *old;

    enabled = CpuGetStatus();
    enabled &= 0x10000;
    if (enabled) {
        do {
            CpuDisableInt();
            CpuSyncP();
        } while (CpuGetStatus() & 0x10000);
    }
    next = D_0016468C + incr;
    if (func_00126B80() < next) {
        *func_0011A1A0() = 12;
        if (enabled) {
            CpuEnableInt();
        }
        return (void *)-1;
    }
    old = D_0016468C;
    D_0016468C = next;
    if (enabled) {
        CpuEnableInt();
    }
    return old;
}
