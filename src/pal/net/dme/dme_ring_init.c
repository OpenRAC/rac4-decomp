/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00151598. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u32 readIndex;
    u32 writeIndex;
    u32 capacity;
    u32 used;
    u8 *data;
    u8 *scratch;
} DmeRing;

extern void *libc_memset(void *, s32, u32);
extern s32 dme_heap_calloc(void *, unsigned long);

/* Allocates capacity bytes for a ring buffer and keeps scratch for compaction. Returns 0, 2 for
   bad input or 100 when allocation fails. */
s32 func_01EA6C60__pal(DmeRing *ring, u32 capacity, u8 *scratch) {
    if (!ring) {
        return 2;
    }
    if (!capacity) {
        return 2;
    }
    libc_memset(ring, 0, sizeof(*ring));
    if (dme_heap_calloc(&ring->data, capacity)) {
        return 100;
    }
    if (!ring->data) {
        return 100;
    }
    ring->scratch = scratch;
    ring->capacity = capacity;
    ring->writeIndex = 0;
    ring->used = 0;
    ring->readIndex = 0;
    return 0;
}
