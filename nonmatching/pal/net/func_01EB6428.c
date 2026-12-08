/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. SIZE ours 216 / disc 228.
 *
 * The validation exits, predecessor scan and bitmap update merge differently. The bitmap call targets the right PAL address at a different offset.
 * 0/1 checked references match at their offsets; 1 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EB6428 nonmatching/pal/net/func_01EB6428.c --diff
 */
#include "common.h"

typedef struct NetBlock {
    u32 size;
    struct NetBlock *next;
} NetBlock;

typedef struct {
    void *pool;
    u32 total;
    void *bitmap;
    NetBlock *head;
} NetPool;

extern void func_01EB6890(void *bitmap, u32 block);

/* Unlinks a known allocation and clears its bitmap entries. */
s32 func_01EB6428(NetPool *pool, NetBlock *block)
{
    void *bitmap;
    NetBlock *previous;

    if (pool == NULL) {
        return 2;
    }
    bitmap = pool->bitmap;
    if (bitmap == NULL || pool->pool == NULL || block == NULL) {
        return 2;
    }
    previous = pool->head;
    if (block == previous) {
        pool->head = block->next;
        pool->total -= block->size + 8;
    } else {
        while (previous != NULL) {
            NetBlock *entry = previous->next;
            if (entry == block) {
                previous->next = entry->next;
                pool->total -= entry->size + 8;
                goto removed;
            }
            previous = entry;
        }
        return 0x12C;
    }

removed:
    func_01EB6890(bitmap, (u32)block);
    return 0;
}
