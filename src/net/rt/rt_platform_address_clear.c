/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, u32);
// Clears 0x8 bytes and returns the destination.
void *rt_platform_address_clear(void *p) {
    return libc_memset(p, 0, 0x8);
}
