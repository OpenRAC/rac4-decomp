/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_buffer_free(void *);

/* Frees an aligned allocation. Returns 0, or -1 on failure. */
s32 net_ring_free_aligned(void *buffer) {
    return (dme_buffer_free(buffer) == 0) ? 0 : -1;
}
