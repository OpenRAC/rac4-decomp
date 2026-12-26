#include "common.h"
#include "names/core.h"

extern s32 libc_malloc(s32 arg0);
extern void libc_mallinfo(s32 arg0);
extern s32 D_0021DFC8;
/* Fill a state block, publish its derived value, and allocate. */
void *net_heap_alloc(s32 arg0)
{
    s32 buf[0xC];
    libc_mallinfo((s32)buf);
    D_0021DFC8 = buf[7] + arg0;
    return (void *)libc_malloc(arg0);
}
