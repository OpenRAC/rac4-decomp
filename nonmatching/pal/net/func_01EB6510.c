/* cflags: @ee296 -O2 -G0 -fno-gcse */
/*
 * PAL near match. SIZE ours 468 / disc 472.
 *
 * The shared invalid-input exit and the pool/span registers are scheduled differently. The existing prefix and the reverse span iteration follow the retail order.
 * The routine assumes a valid block slot, a prefix that fits the old block, and a bounded span count and total. The allocator and bitmap helpers use 32-bit block addresses.
 * 0/4 checked references match at their offsets. 4/4 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EB6510 nonmatching/pal/net/func_01EB6510.c --diff
 */
#include "common.h"

typedef struct {
    void *data;
    s32 size;
} PalNetSpan;

typedef struct {
    PalNetSpan v[8];
    s32 total;
    s32 count;
} PalNetSpans;


typedef struct PalNetBlock {
    u32 size;
    struct PalNetBlock *next;
    u8 bytes[1];
} PalNetBlock;

typedef struct {
    u32 capacity;
    u32 used;
    void *bitmap;
    PalNetBlock *head;
} PalNetBlockPool;

extern s32 func_01EB6788(void *bitmap, u32 size);
extern void func_01EB6890(void *bitmap, u32 address);
extern void func_0011A370(void *dest, const void *source, s32 size);

/* Replaces an allocated block with a larger block and appends the supplied spans. */
s32 func_01EB6510(PalNetBlockPool *pool, PalNetBlock **block, PalNetSpans *spans,
                  s32 prefix)
{
    PalNetBlock *old;
    PalNetBlock *replacement;
    PalNetBlock *previous;
    u32 size;
    u8 *dest;
    s32 i;

    if (pool == NULL) goto invalid;
    if (pool->bitmap == NULL) return 2;
    if (pool->capacity == 0) goto invalid;
    old = *block;
    if (old == NULL || spans == NULL || spans->total == 0) {
        return 2;
    }
    size = old->size + spans->total + 8;
    if (pool->capacity - pool->used < size) {
        return 0x12D;
    }
    replacement = (PalNetBlock *)func_01EB6788(pool->bitmap, size);
    if (replacement == NULL) {
        return 0x12D;
    }
    old = *block;
    replacement->size = old->size + spans->total;
    dest = replacement->bytes + prefix;
    func_0011A370(replacement->bytes, old->bytes, prefix);
    for (i = spans->count - 1; i >= 0; i--) {
        PalNetSpan *span = &spans->v[i];
        if (span->data != NULL && span->size != 0) {
            func_0011A370(dest, span->data, span->size);
            dest += span->size;
        }
    }
    previous = pool->head;
    old = *block;
    if (previous == old) {
        replacement->next = old->next;
        pool->head = replacement;
    } else {
        while (previous != NULL && previous->next != old) {
            previous = previous->next;
        }
        if (previous == NULL) {
            return 0x12C;
        }
        replacement->next = old->next;
        previous->next = replacement;
    }
    func_01EB6890(pool->bitmap, (u32)*block);
    *block = replacement;
    pool->used += spans->total;
    return 0;
invalid:
    return 2;
}
