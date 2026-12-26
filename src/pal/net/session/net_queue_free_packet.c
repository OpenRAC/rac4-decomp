/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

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

extern void net_pool_free(void *bitmap, u32 block);

/* Unlinks a known allocation and clears its bitmap entries. */
s32 net_queue_free_packet(NetPool *pool, NetBlock *block)
{
    void *bitmap;
    NetBlock *head;
    NetBlock *previous;
    NetBlock *entry;

    if (!pool)
        goto invalid;
    bitmap = pool->bitmap;
    if (!bitmap)
        return 2;
    if (!pool->pool) {
invalid:
        return 2;
    }
    if (!block)
        return 2;
    head = pool->head;
    if (block != head)
        goto search;
    pool->head = block->next;
    pool->total -= block->size + 8;
    net_pool_free(bitmap, (u32)block);
    return 0;

unlink:
    previous->next = entry->next;
    pool->total -= entry->size + 8;
    net_pool_free(bitmap, (u32)entry);
    return 0;

search:
    previous = head;
    if (previous) {
        do {
            entry = previous->next;
            if (entry == block)
                goto unlink;
            previous = entry;
        } while (previous);
    }
    return 0x12C;
}
