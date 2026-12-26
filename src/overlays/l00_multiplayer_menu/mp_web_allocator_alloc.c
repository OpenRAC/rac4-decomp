#include "net_allocator.h"
#include "names/core.h"
#include "names/levels.h"

extern void *net_heap_alloc(s32);

/* Forward the requested size to the allocation helper. */
void *mp_web_allocator_alloc(Rac4Allocator *self, u32 size, u32 alignment, s32 line, const char *file)
{
    return net_heap_alloc((s32)size);
}
