/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, u32);
/* Clear a sixteen-byte object. */
void *rt_socket_reset(s32 *p)
{
    void *result = libc_memset(p, 0, 16);
    *p = 0;
    return result;
}
