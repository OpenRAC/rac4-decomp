/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, u32);
// Clears the object and returns zero.
s32 func_01EDB388(void *p) {
    libc_memset(p, 0, 0x114);
    return 0;
}
