/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_heap_free(void *);

/* Frees the allocation referenced by slot. Returns 0, or -1 on failure. */
s32 net_ring_free(void *slot) {
    return (dme_heap_free(slot) == 0) ? 0 : -1;
}
