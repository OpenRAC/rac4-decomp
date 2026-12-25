#include "common.h"
#include "names/net.h"

extern s32 dme_buffer_alloc(s32, s32, s32);

/* Allocates size bytes at the given alignment and stores the buffer through out. Returns 0, or
   -1 on failure. */
s32 net_ring_alloc_aligned(s32 out, s32 size, s32 alignment) {
    return (dme_buffer_alloc(out, size, alignment & 0xFFFF) == 0) ? 0 : -1;
}
