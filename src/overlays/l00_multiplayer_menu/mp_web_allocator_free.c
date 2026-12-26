#include "net_allocator.h"
#include "names/core.h"
#include "names/levels.h"

extern void net_heap_free(s32);

/* Forward the pointer to the release helper. */
void mp_web_allocator_free(Rac4Allocator *self, void *pointer)
{
    net_heap_free((s32)pointer);
}
