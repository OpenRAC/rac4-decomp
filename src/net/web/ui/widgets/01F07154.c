/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, u32);
// Clears 0x40 bytes and returns the destination.
void *func_01F07154(void *p) {
    return libc_memset(p, 0, 0x40);
}
