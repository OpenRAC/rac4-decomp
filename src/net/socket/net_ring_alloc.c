/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_heap_alloc(s32, s64);

/* Allocates size bytes through the runtime allocator into out. Returns 0, or -1 on failure. */
s32 net_ring_alloc(s32 out, s32 size) {
    return dme_heap_alloc(out, (s64)size) != 0 ? -1 : 0;
}
