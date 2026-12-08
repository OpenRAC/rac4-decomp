/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. Stock verdict: SIZE ours 324 / disc 336.
 * Positional PAL relocation audit: 0/2 references agree in both carriers.
 * Both call targets occur at displaced retail offsets: 01EB6788 at +0x80 and 0011A370 at
 * +0xD8.
 * The common invalid-input exit, reverse span loop and insertion branch scheduling still
 * differ.
 * The GNU trailing zero-length payload describes allocated storage. The pool must satisfy used
 * <= capacity, and the valid span count and total must fit the shared eight-entry layout and
 * the allocated block.
 * Existing declarations in 01EB6408, 01EC1670 and 01EC19D0 treat the status word as a pointer.
 * This candidate uses the two-argument allocator and a status return.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EB62B8__pal nonmatching/pal/net/func_01EB62B8.c --diff
 */
#include "pal/net_peers.h"

typedef struct PalNetBlock {
    s32 size;
    struct PalNetBlock *next;
    u8 data[0];
} PalNetBlock;

typedef struct PalNetBlockPool {
    u32 capacity;
    u32 used;
    void *bitmap;
    PalNetBlock *head;
} PalNetBlockPool;

extern void *func_0011A370(void *destination, const void *source, u32 size);
extern s32 func_01EB6788(void *bitmap, u32 size);

/* Allocates a block, copies the supplied spans in reverse order, and inserts it after previous. */
s32 func_01EB62B8__pal(PalNetBlockPool *pool, PalNetBlock *previous, PalNetSpans *spans)
{
    u32 size;
    u32 capacity;
    void *bitmap;
    PalNetBlock *block;
    u8 *dest;
    s32 index;

    if (pool == NULL) goto invalid;
    bitmap = pool->bitmap;
    if (bitmap == NULL) return 2;
    capacity = pool->capacity;
    if (capacity == 0) goto invalid;
    if (spans == NULL) return 2;
    if (spans->total == 0) return 2;
    size = (u32)spans->total + 8;
    if (capacity - pool->used < size) return 0x12D;
    block = (PalNetBlock *)(u32)func_01EB6788(bitmap, size);
    if (block == NULL) return 0x12D;
    block->size = spans->total;
    index = spans->count - 1;
    dest = block->data;
    for (; index >= 0; index--) {
        PalNetSpan *span = &spans->v[index];
        if (span->data != NULL && span->size != 0) {
            func_0011A370(dest, span->data, span->size);
            dest += span->size;
        }
    }
    if (previous == NULL) {
        block->next = pool->head;
        pool->head = block;
    } else {
        block->next = previous->next;
        previous->next = block;
    }
    pool->used += size;
    return 0;

invalid:
    return 2;
}
