/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 332 / disc 336.
 *
 * The backward traversal stays inside the declared span array and one-past endpoint, avoiding an invalid one-before pointer.
 *
 * Stopped after 8 stock PAL runs. Best faithful candidate p2.c is SIZE 332/336. The backward loop starts at one-past the declared span array and predecrements before each live access, with no one-before pointer. The target instead holds a cursor at the size word, reloads that size after the copy, and splits the invalid capacity return into an earlier common block. Plausible source alternatives tested the common-return placement, insertion order, unsigned byte index and whole-file optimization. None recovered those blocks plus the allocator-result move. p1.c reproduced retained source after the initial edit failed to apply.
 *
 * 01EB6788 consumes bitmap and size, returning an allocated address in the tracked s32 ABI. 01EBFB30 at 01EBFC90 reaches the block insertion and maps its nonzero status to 3, corroborating the status result. The known direct caller and wrapper declarations in 01EB6408, 01EC1670 and 01EC19D0 remain pointer typed and need reconciliation before landing. Pool used must be at most capacity, count must be in [0,8], and the sum of live span lengths must fit the allocated payload. The near preserves the target's two calls with canonical names. Retail copies were inventoried in the packet, but there is no exact object or all-carrier relocation audit.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EB62B8__pal nonmatching/pal/net/func_01EB62B8.c --diff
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
    if (index >= 0) {
        PalNetSpan *span = spans->v + spans->count;
        do {
            --span;
            if (span->data != NULL && span->size != 0) {
                func_0011A370(dest, span->data, span->size);
                dest += span->size;
            }
        } while (--index >= 0);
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
