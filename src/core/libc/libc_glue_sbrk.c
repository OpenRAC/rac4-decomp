/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 *libc_heap_break;
extern u8 *end_of_heap(void);
extern s32 *libc_errno_ptr(void);

/* Moves the end of the heap up by the request, or sets ENOMEM and returns -1. */
void *libc_glue_sbrk(s32 incr)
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
    next = libc_heap_break + incr;
    if (end_of_heap() < next) {
        *libc_errno_ptr() = 12;
        if (enabled) {
            CpuEnableInt();
        }
        return (void *)-1;
    }
    old = libc_heap_break;
    libc_heap_break = next;
    if (enabled) {
        CpuEnableInt();
    }
    return old;
}
