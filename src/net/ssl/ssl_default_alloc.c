/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_heap_alloc(s32 *, u64);
/* Default allocation routine of the secure-link library. */
s32 ssl_default_alloc(u32 size)
{
    s32 result = 0;
    dme_heap_alloc(&result, (u64)size);
    return result;
}
