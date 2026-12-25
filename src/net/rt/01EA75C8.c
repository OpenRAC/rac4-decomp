/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, u32);
/* Clear a sixteen-byte object. */
void *func_01EA75C8(s32 *p)
{
    void *result = libc_memset(p, 0, 16);
    *p = 0;
    return result;
}
